/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) OpenStudio Coalition and other contributors.
*  See also https://openstudiocoalition.org/about/software_license/
***********************************************************************************************************************/

#include "DOASScene.hpp"
#include "OSAppBase.hpp"
#include "OSDocument.hpp"
#include "../shared_gui_components/GraphicsItems.hpp"
#include "../shared_gui_components/IconLibrary.hpp"

#include <openstudio/model/AirLoopHVAC_Impl.hpp>
#include <openstudio/model/AirLoopHVACDedicatedOutdoorAirSystem_Impl.hpp>
#include <openstudio/model/AirLoopHVACOutdoorAirSystem.hpp>
#include <openstudio/model/HVACComponent_Impl.hpp>
#include <openstudio/model/Model.hpp>
#include <openstudio/model/Model_Impl.hpp>

#include <QCoreApplication>
#include <QFontMetrics>
#include <QGraphicsSceneMouseEvent>
#include <QGraphicsView>
#include <QMessageBox>
#include <QPainter>
#include <QTimer>

#include <algorithm>
#include <vector>

namespace openstudio {

namespace {

QPen ductPen() {
  return {Qt::black, 4, Qt::SolidLine, Qt::RoundCap};
}

}  // namespace

// DOASAirLoopItem

DOASAirLoopItem::DOASAirLoopItem(const model::AirLoopHVAC& airLoop, QGraphicsItem* parent) : GridItem(parent), m_airLoop(airLoop) {
  setHGridLength(hGridLength);
  setCursor(Qt::PointingHandCursor);

  // For the remove button. Not selectable: clicking navigates to the air loop instead
  setModelObject(m_airLoop);
  setFlag(QGraphicsItem::ItemIsSelectable, false);
  setDeletable(true);
  // On the icon's corner, as for a zone
  m_removeButtonItem->setPos(iconRect().right() - 17, iconRect().bottom() - 17);
}

QRect DOASAirLoopItem::iconRect() const {
  return {(m_hLength * 50) - 32, 4, 64, 64};
}

void DOASAirLoopItem::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) {
  // Gray band and hover highlight, as for the other branch items
  GridItem::paint(painter, option, widget);

  painter->setRenderHint(QPainter::Antialiasing, true);

  const QRect icon = iconRect();

  painter->setPen(ductPen());
  painter->drawLine(0, 50, icon.left(), 50);
  painter->drawLine(icon.right(), 50, m_hLength * 100, 50);

  painter->drawPixmap(icon, QPixmap(":/images/air_loop.png"));

  QFont font = painter->font();
  font.setPixelSize(12);
  painter->setFont(font);
  painter->setPen(QPen(Qt::black, 1));
  const QRect textRect(0, 72, m_hLength * 100, 26);
  const QString name = QFontMetrics(font).elidedText(QString::fromStdString(m_airLoop.nameString()), Qt::ElideRight, textRect.width());
  painter->drawText(textRect, Qt::AlignHCenter | Qt::AlignTop, name);
}

void DOASAirLoopItem::mousePressEvent(QGraphicsSceneMouseEvent* event) {
  GridItem::mousePressEvent(event);
  if (event->button() == Qt::LeftButton) {
    event->accept();
  }
}

void DOASAirLoopItem::mouseReleaseEvent(QGraphicsSceneMouseEvent* event) {
  if ((event->button() == Qt::LeftButton) && boundingRect().contains(event->pos()) && !m_airLoop.handle().isNull()) {
    event->accept();
    model::ModelObject airLoop = m_airLoop;
    emit innerNodeClicked(airLoop);
    return;
  }
  GridItem::mouseReleaseEvent(event);
}

// DOASSplitterItem and DOASMixerItem

namespace {

void paintSingleBranch(QPainter* painter, IddObjectType iconType) {
  painter->setRenderHint(QPainter::Antialiasing, true);
  painter->setPen(ductPen());
  painter->drawLine(0, 50, 100, 50);
  painter->drawPixmap(12, 12, 75, 75, *IconLibrary::Instance().findIcon(iconType.value()));
}

}  // namespace

void DOASSplitterItem::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) {
  if (numberBranches() != 1) {
    SplitterItem::paint(painter, option, widget);
    return;
  }
  GridItem::paint(painter, option, widget);
  paintSingleBranch(painter, IddObjectType::OS_AirLoopHVAC_ZoneSplitter);
}

void DOASMixerItem::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) {
  if (numberBranches() != 1) {
    MixerItem::paint(painter, option, widget);
    return;
  }
  GridItem::paint(painter, option, widget);
  paintSingleBranch(painter, IddObjectType::OS_AirLoopHVAC_ZoneMixer);
}

// DOASCenterItem

DOASCenterItem::DOASCenterItem(const model::AirLoopHVACDedicatedOutdoorAirSystem& doas, QGraphicsItem* parent) : GridItem(parent) {
  setModelObject(doas);
}

void DOASCenterItem::paint(QPainter* painter, const QStyleOptionGraphicsItem* /*option*/, QWidget* /*widget*/) {
  // Same as SystemCenterItem::paint, for a single duct
  painter->setRenderHint(QPainter::Antialiasing, true);
  painter->setPen(QPen(Qt::black, 4, Qt::NoPen, Qt::RoundCap));
  painter->setBrush(QBrush(Qt::lightGray, Qt::SolidPattern));
  painter->drawRect(0, 0, 100, 101);
  painter->drawRect((m_hLength - 1) * 100, 0, 100, 101);

  painter->setPen(ductPen());
  painter->drawLine(50, 0, 50, 100);
  painter->drawLine(((m_hLength - 1) * 100) + 50, 0, ((m_hLength - 1) * 100) + 50, 100);
  painter->drawPixmap(((m_hLength - 1) * 100) + 37.5, 25, 25, 25, QPixmap(":/images/arrow.png"));

  painter->setPen(QPen(Qt::black, 1, Qt::DashLine, Qt::RoundCap));
  painter->drawLine(0, 50, m_hLength * 100, 50);

  painter->rotate(180);
  painter->drawPixmap(-62, -75, 25, 25, QPixmap(":/images/arrow.png"));
  painter->rotate(-180);

  if (m_highlight) {
    painter->setPen(Qt::NoPen);
    painter->setBrush(QBrush(QColor(127, 127, 127, 127)));
    painter->drawRect(0, 0, m_hLength * 100, 100);
  }

  QFont font = painter->font();
  font.setPixelSize(20);
  painter->setFont(font);
  painter->setPen(QPen(Qt::black, 1, Qt::SolidLine, Qt::RoundCap));
  painter->drawText(QRect(110, 21, 400, 25), Qt::AlignBottom, QCoreApplication::translate("openstudio::DOASScene", "Outdoor Air Equipment"));
  painter->drawText(QRect(110, 52, 400, 25), Qt::AlignTop, QCoreApplication::translate("openstudio::DOASScene", "Served Air Loops"));
}

// DOASSystemItem

DOASSystemItem::DOASSystemItem(const model::AirLoopHVACDedicatedOutdoorAirSystem& doas, QGraphicsScene* scene) {
  setEnableHighlight(false);

  // Add to the scene before creating the children, so they get connected to the scene's signals
  scene->addItem(this);

  // Laid out like an AirLoopHVAC (see SupplySideItem, SystemCenterItem and DemandSideItem), with the DOAS outdoor air system
  // on the supply side and the served air loops as the demand side branches. The DOAS has no supply/demand nodes, splitter
  // or mixer of its own (the forward translator creates them), so these are drawn without model objects and accept no drops.
  // Only the outdoor air and relief branches of the outdoor air system can be edited.

  const std::vector<model::AirLoopHVAC> airLoops = doas.airLoops();
  // Plus the placeholder branch, always shown like an air loop's demand side drop zone
  const int numberBranches = static_cast<int>(airLoops.size()) + 1;

  // Demand side columns: left vertical, spacer, mixer, branches, splitter, spacer, right vertical
  const int width = 6 + DOASAirLoopItem::hGridLength;

  // Supply side: the outdoor air system on the supply inlet branch, as on an air loop
  model::AirLoopHVACOutdoorAirSystem oaSystem = doas.airLoopHVACOutdoorAirSystem();
  auto* oaSystemItem = new OASystemItem(oaSystem, this);
  // Clicking the mixer inspects the DOAS itself rather than its (mostly ignored) outdoor air system
  oaSystemItem->setMixerModelObject(doas);
  oaSystemItem->setGridPos(1, 0);

  const int supplyRow = oaSystemItem->mixerGridRow();

  auto* supplyLeftElbow = new OneFourStraightItem(this);
  supplyLeftElbow->setGridPos(0, supplyRow);
  auto* supplyInletNode = new TwoFourNodeItem(this);
  supplyInletNode->setGridPos(0, supplyRow + 1);

  for (int i = 1 + oaSystemItem->getHGridLength(); i < width - 1; ++i) {
    auto* straightItem = new OneThreeStraightItem(this);
    straightItem->setGridPos(i, supplyRow);
  }

  auto* supplyRightElbow = new ThreeFourStraightItem(this);
  supplyRightElbow->setGridPos(width - 1, supplyRow);
  auto* supplyOutletNode = new TwoFourNodeItem(this);
  supplyOutletNode->setGridPos(width - 1, supplyRow + 1);

  // Center
  const int centerRow = supplyRow + 2;
  auto* centerItem = new DOASCenterItem(doas, this);
  centerItem->setHGridLength(width);
  centerItem->setGridPos(0, centerRow);

  // Demand side: relief air from the served loops is collected by the mixer on the left, outdoor air distributed by the splitter on the right
  const int demandRow = centerRow + 1;
  const int branchesRow = demandRow + 1;
  const int midpoint = numberBranches - 1;

  auto* demandOutletNode = new TwoFourNodeItem(this);
  demandOutletNode->setGridPos(0, demandRow);
  auto* leftVertical = new VerticalBranchItem(std::vector<model::ModelObject>(), this);
  leftVertical->setPadding(midpoint);
  leftVertical->setGridPos(0, branchesRow);
  auto* demandLeftElbow = new OneTwoStraightItem(this);
  demandLeftElbow->setGridPos(0, branchesRow + midpoint);

  auto* outletSpacer = new OneThreeStraightItem(this);
  outletSpacer->setGridPos(1, branchesRow + midpoint);

  // Clicking the mixer or the splitter selects the DOAS, whose inspector lists the air loops it can serve
  const QString chooseToolTip =
    QCoreApplication::translate("openstudio::DOASScene", "Click to choose the air loops served by %1").arg(QString::fromStdString(doas.nameString()));

  auto* mixerItem = new DOASMixerItem(this);
  mixerItem->setModelObject(doas);
  mixerItem->setNumberBranches(numberBranches);
  mixerItem->setToolTip(chooseToolTip);
  mixerItem->setGridPos(2, branchesRow);

  int row = branchesRow;
  for (const auto& airLoop : airLoops) {
    auto* airLoopItem = new DOASAirLoopItem(airLoop, this);
    airLoopItem->setGridPos(3, row);
    row += 2;
  }

  // Like a demand side drop zone: accepts air loops dragged from My Model (see DOASScene::onItemDropped)
  auto* placeholder = new HorizontalBranchItem(std::vector<model::ModelObject>(), this);
  placeholder->setIsDropZone(true);
  placeholder->setPadding(DOASAirLoopItem::hGridLength);
  placeholder->setText(QCoreApplication::translate("openstudio::DOASScene", "Drag From My Model"));
  placeholder->setGridPos(3, row);

  auto* splitterItem = new DOASSplitterItem(this);
  splitterItem->setModelObject(doas);
  splitterItem->setNumberBranches(numberBranches);
  splitterItem->setToolTip(chooseToolTip);
  splitterItem->setGridPos(3 + DOASAirLoopItem::hGridLength, branchesRow);

  auto* inletSpacer = new OneThreeStraightItem(this);
  inletSpacer->setGridPos(4 + DOASAirLoopItem::hGridLength, branchesRow + midpoint);

  auto* demandRightElbow = new TwoThreeStraightItem(this);
  demandRightElbow->setGridPos(width - 1, branchesRow + midpoint);
  auto* rightVertical = new VerticalBranchItem(std::vector<model::ModelObject>(), this);
  rightVertical->setPadding(midpoint);
  rightVertical->setGridPos(width - 1, branchesRow);
  auto* demandInletNode = new TwoFourNodeItem(this);
  demandInletNode->setGridPos(width - 1, demandRow);

  setHGridLength(width);
  setVGridLength(branchesRow + (2 * numberBranches) - 1);
}

void DOASSystemItem::paint(QPainter* /*painter*/, const QStyleOptionGraphicsItem* /*option*/, QWidget* /*widget*/) {
  // Like SystemItem, the background is left to the children
}

// DOASScene

DOASScene::DOASScene(const model::AirLoopHVACDedicatedOutdoorAirSystem& doas, QObject* parent) : GridScene(parent), m_doas(doas), m_dirty(true) {
  connect(OSAppBase::instance(), &OSAppBase::workspaceObjectAddedPtr, this, &DOASScene::addedWorkspaceObject, Qt::QueuedConnection);

  m_doas.model().getImpl<model::detail::Model_Impl>()->removeWorkspaceObjectPtr.connect<DOASScene, &DOASScene::removedWorkspaceObject>(this);

  // Served air loops are stored on the DOAS itself, so redraw when it changes
  m_doas.getImpl<detail::IdfObject_Impl>()->detail::IdfObject_Impl::onChange.connect<DOASScene, &DOASScene::onDOASChanged>(this);

  // Drops on the placeholder branch, which has no model object
  connect(this, static_cast<void (GridScene::*)(OSItemId)>(&GridScene::hvacComponentDropped), this, &DOASScene::onItemDropped);

  layout();
}

void DOASScene::onItemDropped(const OSItemId& itemId) {
  if (m_doas.handle().isNull()) {
    return;
  }

  boost::optional<model::AirLoopHVAC> airLoop;
  OSDocument* doc = OSAppBase::instance()->currentDocument();
  if (doc->fromModel(itemId)) {
    if (boost::optional<model::ModelObject> modelObject = doc->getModelObject(itemId)) {
      airLoop = modelObject->optionalCast<model::AirLoopHVAC>();
    }
  }

  if (!airLoop) {
    showWarning(tr("A Dedicated Outdoor Air System can only serve an existing air loop: drag one from the My Model tab."));
    return;
  }

  const QString airLoopName = QString::fromStdString(airLoop->nameString());

  // Checked here because AirLoopHVACDedicatedOutdoorAirSystem::addAirLoop returns true without adding it
  if (boost::optional<model::AirLoopHVACDedicatedOutdoorAirSystem> currentDOAS = airLoop->airLoopHVACDedicatedOutdoorAirSystem()) {
    if (currentDOAS->handle() != m_doas.handle()) {
      showWarning(tr("%1 is already served by %2.").arg(airLoopName, QString::fromStdString(currentDOAS->nameString())));
    }
    return;
  }

  if (!airLoop->airLoopHVACOutdoorAirSystem()) {
    showWarning(tr("%1 has no outdoor air system, so it can't be served by a Dedicated Outdoor Air System. Add one to it first.").arg(airLoopName));
    return;
  }

  if (!m_doas.addAirLoop(airLoop.get())) {
    showWarning(tr("Could not add %1 to %2.").arg(airLoopName, QString::fromStdString(m_doas.nameString())));
  }
}

void DOASScene::showWarning(const QString& text) {
  QWidget* parent = views().isEmpty() ? nullptr : views().front();
  QMessageBox::warning(parent, tr("Dedicated Outdoor Air System"), text);
}

model::AirLoopHVACDedicatedOutdoorAirSystem DOASScene::doas() const {
  return m_doas;
}

void DOASScene::layout() {
  if (m_dirty && !m_doas.handle().isNull()) {
    QList<QGraphicsItem*> itemList = items();
    for (auto* item : itemList) {
      // Children are deleted along with their parent
      if (item->parentItem() == nullptr) {
        removeItem(item);
        delete item;
      }
    }

    auto* systemItem = new DOASSystemItem(m_doas, this);

    systemItem->setPos(50, 50);

    setSceneRect(0, 0, (systemItem->getHGridLength() * 100) + 100, (systemItem->getVGridLength() * 100) + 100);

    update();

    m_dirty = false;
  }
}

void DOASScene::layoutLater() {
  m_dirty = true;

  QTimer::singleShot(0, this, &DOASScene::layout);
}

void DOASScene::onDOASChanged() {
  layoutLater();
}

void DOASScene::addedWorkspaceObject(std::shared_ptr<openstudio::detail::WorkspaceObject_Impl> wPtr, const openstudio::IddObjectType& /*type*/,
                                     const openstudio::UUID& /*uuid*/) {
  if (dynamic_cast<model::detail::HVACComponent_Impl*>(wPtr.get()) != nullptr) {
    layoutLater();
  }
}

void DOASScene::removedWorkspaceObject(std::shared_ptr<openstudio::detail::WorkspaceObject_Impl> /*wPtr*/, const openstudio::IddObjectType& /*type*/,
                                       const openstudio::UUID& /*uuid*/) {
  layoutLater();
}

}  // namespace openstudio
