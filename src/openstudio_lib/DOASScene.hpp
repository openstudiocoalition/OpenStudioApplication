/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) OpenStudio Coalition and other contributors.
*  See also https://openstudiocoalition.org/about/software_license/
***********************************************************************************************************************/

#ifndef OPENSTUDIO_DOASSCENE_HPP
#define OPENSTUDIO_DOASSCENE_HPP

#include "GridScene.hpp"
#include "GridItem.hpp"

#include <openstudio/model/AirLoopHVAC.hpp>
#include <openstudio/model/AirLoopHVACDedicatedOutdoorAirSystem.hpp>

#include <memory>

namespace openstudio {

namespace detail {
class WorkspaceObject_Impl;
}

// One served AirLoopHVAC on a branch, drawn like a zone on a demand side: an icon with its name below. Clicking it navigates
// to that air loop, its remove button takes it off the DOAS (the air loop itself is kept).
class DOASAirLoopItem : public GridItem
{
 public:
  static constexpr int hGridLength = 3;

  explicit DOASAirLoopItem(const model::AirLoopHVAC& airLoop, QGraphicsItem* parent = nullptr);

  void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget = nullptr) override;

 protected:
  // Not selectable, so the press must be accepted explicitly to receive the release (as LinkItem does)
  void mousePressEvent(QGraphicsSceneMouseEvent* event) override;

  void mouseReleaseEvent(QGraphicsSceneMouseEvent* event) override;

 private:
  QRect iconRect() const;

  model::AirLoopHVAC m_airLoop;
};

// The DOAS has no splitter or mixer object: they show the DOAS, which would draw its (outdoor air mixer) icon with a single
// branch (only the placeholder, when no air loop is served). These draw the zone splitter/mixer icon instead, like an empty air loop.
class DOASSplitterItem : public SplitterItem
{
 public:
  using SplitterItem::SplitterItem;

  void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget = nullptr) override;
};

class DOASMixerItem : public MixerItem
{
 public:
  using MixerItem::MixerItem;

  void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget = nullptr) override;
};

// The center row between the outdoor air equipment and the served air loops, like an air loop's SystemCenterItem.
// Clicking it selects the DOAS.
class DOASCenterItem : public GridItem
{
 public:
  DOASCenterItem(const model::AirLoopHVACDedicatedOutdoorAirSystem& doas, QGraphicsItem* parent = nullptr);

  void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget = nullptr) override;
};

// Root item of a DOASScene, laid out like an AirLoopHVAC: the DOAS outdoor air system on top, and the served air loops
// as parallel branches below, like the zones on a demand side. Outdoor air goes down the right side to the served loops,
// and their relief air comes back up the left side.
class DOASSystemItem : public GridItem
{
 public:
  DOASSystemItem(const model::AirLoopHVACDedicatedOutdoorAirSystem& doas, QGraphicsScene* scene);

  void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget = nullptr) override;
};

class DOASScene : public GridScene
{
  Q_OBJECT

 public:
  explicit DOASScene(const model::AirLoopHVACDedicatedOutdoorAirSystem& doas, QObject* parent = nullptr);

  model::AirLoopHVACDedicatedOutdoorAirSystem doas() const;

 public slots:

  void addedWorkspaceObject(std::shared_ptr<openstudio::detail::WorkspaceObject_Impl> wPtr, const openstudio::IddObjectType& type,
                            const openstudio::UUID& uuid);

  void removedWorkspaceObject(std::shared_ptr<openstudio::detail::WorkspaceObject_Impl> wPtr, const openstudio::IddObjectType& type,
                              const openstudio::UUID& uuid);

  void layout();

 private:
  void onDOASChanged();

  void layoutLater();

  // Serves the dropped object if it's an existing air loop that can be served, warns otherwise
  void onItemDropped(const OSItemId& itemId);

  void showWarning(const QString& text);

  model::AirLoopHVACDedicatedOutdoorAirSystem m_doas;

  bool m_dirty;
};

}  // namespace openstudio

#endif  // OPENSTUDIO_DOASSCENE_HPP
