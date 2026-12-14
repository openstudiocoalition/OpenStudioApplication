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

#include <cstdint>
#include <memory>
#include <vector>

namespace openstudio {

namespace detail {
class WorkspaceObject_Impl;
}

// Which side of the DOAS outdoor air system a list of served air loops is drawn on.
// Relief: the served loops' relief air flows into the DOAS (left of the mixer).
// OutdoorAir: the DOAS supplies conditioned outdoor air to the served loops (right of the mixer).
enum class DOASServedLoopsSide : std::uint8_t
{
  Relief,
  OutdoorAir
};

// One served AirLoopHVAC, drawn as a labelled box. Clicking it navigates to that air loop.
class DOASAirLoopItem : public GridItem
{
 public:
  DOASAirLoopItem(const model::AirLoopHVAC& airLoop, DOASServedLoopsSide side, QGraphicsItem* parent = nullptr);

  void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget = nullptr) override;

  model::AirLoopHVAC airLoop() const;

 protected:
  void mouseReleaseEvent(QGraphicsSceneMouseEvent* event) override;

 private:
  model::AirLoopHVAC m_airLoop;

  DOASServedLoopsSide m_side;
};

// The list of air loops served by a DOAS, on one side of its outdoor air system, joined by a bus to the mixer.
class DOASServedLoopsItem : public GridItem
{
 public:
  static constexpr int hGridLength = 3;

  DOASServedLoopsItem(const std::vector<model::AirLoopHVAC>& airLoops, DOASServedLoopsSide side, QGraphicsItem* parent = nullptr);

  void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget = nullptr) override;

  unsigned numberOfAirLoops() const;

 private:
  std::vector<DOASAirLoopItem*> m_airLoopItems;

  DOASServedLoopsSide m_side;
};

// Root item of a DOASScene: the DOAS outdoor air system, flanked by the air loops it serves.
class DOASSystemItem : public GridItem
{
 public:
  DOASSystemItem(const model::AirLoopHVACDedicatedOutdoorAirSystem& doas, QGraphicsScene* scene);

  void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget = nullptr) override;

 private:
  OASystemItem* m_oaSystemItem;

  DOASServedLoopsItem* m_reliefLoopsItem;

  DOASServedLoopsItem* m_oaLoopsItem;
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

  model::AirLoopHVACDedicatedOutdoorAirSystem m_doas;

  bool m_dirty;
};

}  // namespace openstudio

#endif  // OPENSTUDIO_DOASSCENE_HPP
