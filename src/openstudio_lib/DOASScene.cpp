/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) OpenStudio Coalition and other contributors.
*  See also https://openstudiocoalition.org/about/software_license/
***********************************************************************************************************************/

#include "DOASScene.hpp"
#include "OSAppBase.hpp"

#include <openstudio/model/AirLoopHVACOutdoorAirSystem.hpp>
#include <openstudio/model/HVACComponent_Impl.hpp>
#include <openstudio/model/Model.hpp>
#include <openstudio/model/Model_Impl.hpp>

#include <QCoreApplication>
#include <QFontMetrics>
#include <QGraphicsSceneMouseEvent>
#include <QPainter>
#include <QTimer>

#include <algorithm>

namespace openstudio {

namespace {

void paintBackground(QPainter* painter, int hLength, int vLength) {
  painter->setPen(Qt::NoPen);
  painter->setBrush(QBrush(Qt::lightGray, Qt::SolidPattern));
  painter->drawRect(0, 0, hLength * 100, vLength * 100);
}

QPen ductPen() {
  return {Qt::black, 4, Qt::SolidLine, Qt::RoundCap};
}

}  // namespace

// DOASAirLoopItem

DOASAirLoopItem::DOASAirLoopItem(const model::AirLoopHVAC& airLoop, DOASServedLoopsSide side, QGraphicsItem* parent)
  : GridItem(parent), m_airLoop(airLoop), m_side(side) {
  setHGridLength(2);
  setCursor(Qt::PointingHandCursor);
  if (m_side == DOASServedLoopsSide::Relief) {
    setToolTip(QCoreApplication::translate("openstudio::DOASScene", "Relief air from %1. Click to go to this air loop.").arg(QString::fromStdString(m_airLoop.nameString())));
  } else {
    setToolTip(QCoreApplication::translate("openstudio::DOASScene", "Outdoor air to %1. Click to go to this air loop.").arg(QString::fromStdString(m_airLoop.nameString())));
  }
}

model::AirLoopHVAC DOASAirLoopItem::airLoop() const {
  return m_airLoop;
}

void DOASAirLoopItem::paint(QPainter* painter, const QStyleOptionGraphicsItem* /*option*/, QWidget* /*widget*/) {
  paintBackground(painter, m_hLength, m_vLength);

  painter->setRenderHint(QPainter::Antialiasing, true);

  // The box sits away from the bus; the duct stub joins them
  const bool isRelief = (m_side == DOASServedLoopsSide::Relief);
  const QRect box = isRelief ? QRect(10, 25, 165, 50) : QRect(25, 25, 165, 50);

  painter->setPen(ductPen());
  if (isRelief) {
    painter->drawLine(box.right(), 50, 200, 50);
  } else {
    painter->drawLine(0, 50, box.left(), 50);
  }

  painter->setPen(QPen(Qt::black, 2, Qt::SolidLine, Qt::RoundCap));
  painter->setBrush(m_highlight ? QBrush(QColor(200, 200, 200)) : QBrush(Qt::white));
  painter->drawRoundedRect(box, 5.0, 5.0);

  QFont font = painter->font();
  font.setPixelSize(14);
  painter->setFont(font);
  const QRect textRect = box.adjusted(6, 2, -6, -2);
  const QString name = QFontMetrics(font).elidedText(QString::fromStdString(m_airLoop.nameString()), Qt::ElideRight, textRect.width());
  painter->drawText(textRect, Qt::AlignCenter, name);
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

// DOASServedLoopsItem

DOASServedLoopsItem::DOASServedLoopsItem(const std::vector<model::AirLoopHVAC>& airLoops, DOASServedLoopsSide side, QGraphicsItem* parent)
  : GridItem(parent), m_side(side) {
  setEnableHighlight(false);
  setHGridLength(hGridLength);
  setVGridLength(std::max<int>(1, static_cast<int>(airLoops.size())));

  // Relief: loops on the left, bus on the right (next to the mixer). OutdoorAir: the opposite.
  const int loopColumn = (m_side == DOASServedLoopsSide::Relief) ? 0 : 1;
  int row = 0;
  for (const auto& airLoop : airLoops) {
    auto* item = new DOASAirLoopItem(airLoop, m_side, this);
    item->setGridPos(loopColumn, row);
    m_airLoopItems.push_back(item);
    ++row;
  }
}

unsigned DOASServedLoopsItem::numberOfAirLoops() const {
  return static_cast<unsigned>(m_airLoopItems.size());
}

void DOASServedLoopsItem::paint(QPainter* painter, const QStyleOptionGraphicsItem* /*option*/, QWidget* /*widget*/) {
  paintBackground(painter, m_hLength, m_vLength);

  painter->setRenderHint(QPainter::Antialiasing, true);

  const bool isRelief = (m_side == DOASServedLoopsSide::Relief);
  // The bus column is the one next to the mixer
  const int busColumnLeft = isRelief ? 200 : 0;
  const int busX = busColumnLeft + 50;

  if (m_airLoopItems.empty()) {
    const QRect box = isRelief ? QRect(10, 25, 230, 50) : QRect(60, 25, 230, 50);
    painter->setPen(ductPen());
    if (isRelief) {
      painter->drawLine(box.right(), 50, 300, 50);
    } else {
      painter->drawLine(0, 50, box.left(), 50);
    }
    painter->setBrush(Qt::NoBrush);
    painter->setPen(QPen(QColor(128, 128, 128), 2, Qt::DashLine, Qt::RoundCap));
    painter->drawRoundedRect(box, 5.0, 5.0);

    QFont font = painter->font();
    font.setPixelSize(14);
    painter->setFont(font);
    painter->setPen(QPen(Qt::black, 1));
    painter->drawText(box, Qt::AlignCenter, QCoreApplication::translate("openstudio::DOASScene", "No Served Air Loops"));
    return;
  }

  painter->setPen(ductPen());
  // Bus from the first to the last served loop
  const int lastRowCenter = ((static_cast<int>(m_airLoopItems.size()) - 1) * 100) + 50;
  painter->drawLine(busX, 50, busX, lastRowCenter);
  for (int row = 0; row < static_cast<int>(m_airLoopItems.size()); ++row) {
    const int y = (row * 100) + 50;
    if (isRelief) {
      painter->drawLine(busColumnLeft, y, busX, y);
    } else {
      painter->drawLine(busX, y, busColumnLeft + 100, y);
    }
  }
  // Connection to the mixer, on the first row
  if (isRelief) {
    painter->drawLine(busX, 50, 300, 50);
  } else {
    painter->drawLine(0, 50, busX, 50);
  }
}

// DOASSystemItem

DOASSystemItem::DOASSystemItem(const model::AirLoopHVACDedicatedOutdoorAirSystem& doas, QGraphicsScene* scene)
  : m_oaSystemItem(nullptr), m_reliefLoopsItem(nullptr), m_oaLoopsItem(nullptr) {
  setEnableHighlight(false);

  // Add to the scene before creating the children, so they get connected to the scene's signals
  scene->addItem(this);

  const std::vector<model::AirLoopHVAC> airLoops = doas.airLoops();

  model::AirLoopHVACOutdoorAirSystem oaSystem = doas.airLoopHVACOutdoorAirSystem();
  m_oaSystemItem = new OASystemItem(oaSystem, this);
  // Clicking the mixer inspects the DOAS itself rather than its (mostly ignored) outdoor air system
  m_oaSystemItem->setMixerModelObject(doas);

  const int mixerRow = m_oaSystemItem->mixerGridRow();

  m_reliefLoopsItem = new DOASServedLoopsItem(airLoops, DOASServedLoopsSide::Relief, this);
  m_reliefLoopsItem->setGridPos(0, mixerRow);

  m_oaSystemItem->setGridPos(DOASServedLoopsItem::hGridLength, 0);

  m_oaLoopsItem = new DOASServedLoopsItem(airLoops, DOASServedLoopsSide::OutdoorAir, this);
  m_oaLoopsItem->setGridPos(DOASServedLoopsItem::hGridLength + m_oaSystemItem->getHGridLength(), mixerRow);

  setHGridLength((2 * DOASServedLoopsItem::hGridLength) + m_oaSystemItem->getHGridLength());
  setVGridLength(std::max(m_oaSystemItem->getVGridLength(), mixerRow + m_oaLoopsItem->getVGridLength()));
}

void DOASSystemItem::paint(QPainter* painter, const QStyleOptionGraphicsItem* /*option*/, QWidget* /*widget*/) {
  paintBackground(painter, m_hLength, m_vLength);
}

// DOASScene

DOASScene::DOASScene(const model::AirLoopHVACDedicatedOutdoorAirSystem& doas, QObject* parent)
  : GridScene(parent), m_doas(doas), m_dirty(true) {
  connect(OSAppBase::instance(), &OSAppBase::workspaceObjectAddedPtr, this, &DOASScene::addedWorkspaceObject, Qt::QueuedConnection);

  m_doas.model().getImpl<model::detail::Model_Impl>()->removeWorkspaceObjectPtr.connect<DOASScene, &DOASScene::removedWorkspaceObject>(this);

  // Served air loops are stored on the DOAS itself, so redraw when it changes
  m_doas.getImpl<detail::IdfObject_Impl>()->detail::IdfObject_Impl::onChange.connect<DOASScene, &DOASScene::onDOASChanged>(this);

  layout();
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

void DOASScene::removedWorkspaceObject(std::shared_ptr<openstudio::detail::WorkspaceObject_Impl> /*wPtr*/,
                                       const openstudio::IddObjectType& /*type*/, const openstudio::UUID& /*uuid*/) {
  layoutLater();
}

}  // namespace openstudio
