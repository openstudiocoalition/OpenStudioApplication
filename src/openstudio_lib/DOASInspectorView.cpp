/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) OpenStudio Coalition and other contributors.
*  See also https://openstudiocoalition.org/about/software_license/
***********************************************************************************************************************/

#include "DOASInspectorView.hpp"
#include "LibraryTabWidget.hpp"

#include "../model_editor/InspectorGadget.hpp"
#include "../openstudio_qt_utils/Utilities.hpp"

#include <openstudio/model/AirLoopHVAC.hpp>
#include <openstudio/model/AirLoopHVAC_Impl.hpp>
#include <openstudio/model/AirLoopHVACDedicatedOutdoorAirSystem_Impl.hpp>
#include <openstudio/model/AirLoopHVACOutdoorAirSystem.hpp>
#include <openstudio/model/AirLoopHVACOutdoorAirSystem_Impl.hpp>
#include <openstudio/model/Model.hpp>

#include <QCheckBox>
#include <QLabel>
#include <QPainter>
#include <QScrollArea>
#include <QStyleOption>
#include <QVBoxLayout>

#include <algorithm>

namespace openstudio {

// DOASAirLoopChooserView

DOASAirLoopChooserView::DOASAirLoopChooserView(QWidget* parent) : QWidget(parent), m_readOnly(false), m_vLayout(new QVBoxLayout()) {
  m_vLayout->setContentsMargins(0, 0, 0, 0);
  setLayout(m_vLayout);
}

void DOASAirLoopChooserView::setDOAS(const model::AirLoopHVACDedicatedOutdoorAirSystem& doas, bool readOnly) {
  m_doas = doas;
  m_readOnly = readOnly;
  layoutView();
}

void DOASAirLoopChooserView::layoutView() {
  setUpdatesEnabled(false);

  QLayoutItem* child = nullptr;
  while ((child = m_vLayout->takeAt(0)) != nullptr) {
    delete child->widget();
    delete child;
  }

  if (!m_doas || m_doas->handle().isNull()) {
    setUpdatesEnabled(true);
    return;
  }

  auto* label = new QLabel(tr("Served Air Loops"));
  label->setObjectName("IGHeader");
  m_vLayout->addWidget(label);

  auto airLoops = m_doas->model().getConcreteModelObjects<model::AirLoopHVAC>();
  std::sort(airLoops.begin(), airLoops.end(), WorkspaceObjectNameLess());

  for (const auto& airLoop : airLoops) {
    auto* checkBox = new QCheckBox(toQString(airLoop.nameString()));

    const bool served = m_doas->airLoopIndex(airLoop).has_value();
    checkBox->setChecked(served);

    // An air loop that is served can always be unchecked. Otherwise, only allow the ones the forward translator supports
    if (!served) {
      if (boost::optional<model::AirLoopHVACDedicatedOutdoorAirSystem> otherDOAS = airLoop.airLoopHVACDedicatedOutdoorAirSystem()) {
        checkBox->setEnabled(false);
        checkBox->setToolTip(tr("Already served by %1").arg(toQString(otherDOAS->nameString())));
      } else if (!airLoop.airLoopHVACOutdoorAirSystem()) {
        checkBox->setEnabled(false);
        checkBox->setToolTip(tr("This air loop has no outdoor air system"));
      }
    }

    if (m_readOnly) {
      checkBox->setEnabled(false);
    }

    connect(checkBox, &QCheckBox::clicked, this, [this, airLoop](bool checked) { onAirLoopClicked(airLoop, checked); });

    m_vLayout->addWidget(checkBox);
  }

  if (airLoops.empty()) {
    m_vLayout->addWidget(new QLabel(tr("There are no air loops in the model")));
  }

  m_vLayout->addStretch();

  setUpdatesEnabled(true);
}

void DOASAirLoopChooserView::onAirLoopClicked(const model::AirLoopHVAC& airLoop, bool checked) {
  if (!m_doas || m_doas->handle().isNull() || airLoop.handle().isNull()) {
    return;
  }

  if (checked) {
    m_doas->addAirLoop(airLoop);
  } else {
    m_doas->removeAirLoop(airLoop);
  }

  // The checkbox emitting this signal is deleted by the relayout, so do it after this slot returns
  QMetaObject::invokeMethod(this, &DOASAirLoopChooserView::layoutView, Qt::QueuedConnection);
}

void DOASAirLoopChooserView::paintEvent(QPaintEvent* /*event*/) {
  QStyleOption opt;
  opt.initFrom(this);
  QPainter p(this);
  style()->drawPrimitive(QStyle::PE_Widget, &opt, &p, this);
}

// DOASInspectorView

DOASInspectorView::DOASInspectorView(QWidget* parent)
  : BaseInspectorView(parent), m_mainLayout(nullptr), m_inspectorGadget(nullptr), m_airLoopChooserView(new DOASAirLoopChooserView()) {
  auto* scrollArea = new QScrollArea();
  scrollArea->setWidgetResizable(true);
  scrollArea->setFrameStyle(QFrame::NoFrame);

  auto* widget = new QWidget();
  m_mainLayout = new QVBoxLayout(widget);
  m_mainLayout->setSpacing(0);
  m_mainLayout->setContentsMargins(0, 0, 0, 0);
  m_mainLayout->addWidget(m_airLoopChooserView);
  scrollArea->setWidget(widget);

  m_libraryTabWidget->addTab(scrollArea, ":/images/properties_icon_on.png", ":/images/properties_icon_off.png");
}

void DOASInspectorView::layoutModelObject(model::ModelObject& modelObject, bool readOnly, bool displayIP, bool displayAdditionalProps) {
  boost::optional<model::AirLoopHVACDedicatedOutdoorAirSystem> doas = modelObject.optionalCast<model::AirLoopHVACDedicatedOutdoorAirSystem>();
  if (!doas) {
    return;
  }

  delete m_inspectorGadget;

  // Arguments: no indent, no bridge, hide comments, show all fields, recursive, locked if read only
  m_inspectorGadget = new InspectorGadget(modelObject, 0, nullptr, false, true, true, readOnly);
  // The gadget lays the object out in IP without additional properties when constructed; each change below rebuilds it
  if (!displayIP) {
    m_inspectorGadget->setUnitSystem(InspectorGadget::SI);
  }
  if (displayAdditionalProps) {
    m_inspectorGadget->setDisplayAdditionalProps(true);
  }
  connect(this, &DOASInspectorView::toggleUnitsClicked, m_inspectorGadget, &InspectorGadget::toggleUnitsClicked);
  connect(this, &DOASInspectorView::toggleDisplayAdditionalPropsClicked, m_inspectorGadget, &InspectorGadget::toggleDisplayAdditionalPropsClicked);
  connect(m_inspectorGadget, &InspectorGadget::workspaceObjectRemoved, this, &BaseInspectorView::workspaceObjectRemoved);
  // Fields first, then the served air loops
  m_mainLayout->insertWidget(0, m_inspectorGadget);

  m_airLoopChooserView->setDOAS(doas.get(), readOnly);
}

}  // namespace openstudio
