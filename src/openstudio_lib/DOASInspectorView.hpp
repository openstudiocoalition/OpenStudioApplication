/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) OpenStudio Coalition and other contributors.
*  See also https://openstudiocoalition.org/about/software_license/
***********************************************************************************************************************/

#ifndef OPENSTUDIO_DOASINSPECTORVIEW_HPP
#define OPENSTUDIO_DOASINSPECTORVIEW_HPP

#include "InspectorView.hpp"

#include <openstudio/model/AirLoopHVACDedicatedOutdoorAirSystem.hpp>

#include <boost/optional.hpp>

#include <QWidget>

class QVBoxLayout;
class InspectorGadget;

namespace openstudio {

// Checkbox list of the model's AirLoopHVACs, to choose the ones served by a DOAS.
// Mirrors the ZoneChooserView shown when clicking an air loop's splitter.
class DOASAirLoopChooserView : public QWidget
{
  Q_OBJECT;

 public:
  explicit DOASAirLoopChooserView(QWidget* parent = nullptr);

  void setDOAS(const model::AirLoopHVACDedicatedOutdoorAirSystem& doas, bool readOnly);

  void layoutView();

 protected:
  void paintEvent(QPaintEvent* event) override;

 private:
  void onAirLoopClicked(const model::AirLoopHVAC& airLoop, bool checked);

  boost::optional<model::AirLoopHVACDedicatedOutdoorAirSystem> m_doas;

  bool m_readOnly;

  QVBoxLayout* m_vLayout;
};

// Inspector for an AirLoopHVACDedicatedOutdoorAirSystem: its fields, then the air loops it serves.
class DOASInspectorView : public BaseInspectorView
{
  Q_OBJECT;

 public:
  explicit DOASInspectorView(QWidget* parent = nullptr);

  void layoutModelObject(model::ModelObject& modelObject, bool readOnly, bool displayIP, bool displayAdditionalProps = false) override;

 private:
  QVBoxLayout* m_mainLayout;

  InspectorGadget* m_inspectorGadget;

  DOASAirLoopChooserView* m_airLoopChooserView;
};

}  // namespace openstudio

#endif  // OPENSTUDIO_DOASINSPECTORVIEW_HPP
