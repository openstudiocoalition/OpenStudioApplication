/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) OpenStudio Coalition and other contributors.
*  See also https://openstudiocoalition.org/about/software_license/
***********************************************************************************************************************/

#include "HVACSystemsController.hpp"
#include "RefrigerationController.hpp"
#include "RefrigerationGraphicsItems.hpp"
#include "RefrigerationGridController.hpp"
#include "RefrigerationGridView.hpp"
#include "VRFController.hpp"
#include "VRFGraphicsItems.hpp"
#include "LoopLibraryDialog.hpp"
#include "HVACSystemsView.hpp"
#include "DOASScene.hpp"
#include "LoopScene.hpp"
#include "OSAppBase.hpp"
#include "OSDocument.hpp"
#include "RefrigerationScene.hpp"
#include "SwimmingPoolIndoorFloorSurfaceDialog.hpp"
#include "../shared_gui_components/OSSwitch.hpp"
#include "ServiceWaterScene.hpp"
#include "HorizontalTabWidget.hpp"
#include "MainRightColumnController.hpp"
#include "../shared_gui_components/OSViewSwitcher.hpp"
#include "../utilities/CloneFixup.hpp"
#include "../utilities/HeatPumpAirToWaterPlacement.hpp"

#include <openstudio/model/ModelObject.hpp>
#include <openstudio/model/HVACComponent.hpp>
#include <openstudio/model/HVACComponent_Impl.hpp>
#include <openstudio/model/HeatPumpAirToWater.hpp>
#include <openstudio/model/HeatPumpAirToWater_Impl.hpp>
#include <openstudio/model/WaterHeaterMixed.hpp>
#include <openstudio/model/WaterHeaterMixed_Impl.hpp>
#include <openstudio/model/WaterHeaterSizing.hpp>
#include <openstudio/model/WaterHeaterSizing_Impl.hpp>
#include <openstudio/model/WaterToAirComponent.hpp>
#include <openstudio/model/WaterToAirComponent_Impl.hpp>
#include <openstudio/model/WaterToWaterComponent.hpp>
#include <openstudio/model/WaterToWaterComponent_Impl.hpp>
#include <openstudio/model/WaterUseConnections.hpp>
#include <openstudio/model/WaterUseConnections_Impl.hpp>
#include <openstudio/model/WaterUseEquipment.hpp>
#include <openstudio/model/WaterUseEquipment_Impl.hpp>
#include <openstudio/model/WaterUseEquipmentDefinition.hpp>
#include <openstudio/model/WaterUseEquipmentDefinition_Impl.hpp>
#include <openstudio/model/AirLoopHVACOutdoorAirSystem.hpp>
#include <openstudio/model/AirLoopHVACOutdoorAirSystem_Impl.hpp>
#include <openstudio/model/AirLoopHVACUnitaryHeatPumpAirToAir.hpp>
#include <openstudio/model/AirLoopHVACUnitaryHeatPumpAirToAir_Impl.hpp>
#include <openstudio/model/AvailabilityManager.hpp>
#include <openstudio/model/AvailabilityManager_Impl.hpp>
#include <openstudio/model/AvailabilityManagerAssignmentList.hpp>
#include <openstudio/model/AvailabilityManagerAssignmentList_Impl.hpp>

#include <openstudio/model/ChillerElectricEIR.hpp>
#include <openstudio/model/BoilerHotWater.hpp>

#include <openstudio/model/ControllerMechanicalVentilation.hpp>
#include <openstudio/model/ControllerMechanicalVentilation_Impl.hpp>
#include <openstudio/model/ControllerOutdoorAir.hpp>
#include <openstudio/model/ControllerOutdoorAir_Impl.hpp>
#include <openstudio/model/SetpointManager.hpp>
#include <openstudio/model/SetpointManagerSingleZoneReheat.hpp>
#include <openstudio/model/SetpointManagerSingleZoneReheat_Impl.hpp>
#include <openstudio/model/SetpointManagerSingleZoneHeating.hpp>
#include <openstudio/model/SetpointManagerSingleZoneHeating_Impl.hpp>
#include <openstudio/model/SetpointManagerSingleZoneCooling.hpp>
#include <openstudio/model/SetpointManagerSingleZoneCooling_Impl.hpp>
#include <openstudio/model/SetpointManagerScheduled.hpp>
#include <openstudio/model/SetpointManagerScheduled_Impl.hpp>
#include <openstudio/model/SetpointManagerFollowOutdoorAirTemperature.hpp>
#include <openstudio/model/SetpointManagerFollowOutdoorAirTemperature_Impl.hpp>
#include <openstudio/model/SetpointManagerOutdoorAirReset.hpp>
#include <openstudio/model/SetpointManagerOutdoorAirReset_Impl.hpp>
#include <openstudio/model/SetpointManagerFollowGroundTemperature.hpp>
#include <openstudio/model/SetpointManagerFollowGroundTemperature_Impl.hpp>
#include <openstudio/model/SetpointManagerSystemNodeResetTemperature.hpp>
#include <openstudio/model/SetpointManagerSystemNodeResetTemperature_Impl.hpp>
#include <openstudio/model/SetpointManagerWarmest.hpp>
#include <openstudio/model/SetpointManagerWarmest_Impl.hpp>
#include <openstudio/model/SetpointManagerWarmestTemperatureFlow.hpp>
#include <openstudio/model/SetpointManagerWarmestTemperatureFlow_Impl.hpp>
#include <openstudio/model/SetpointManagerColdest.hpp>
#include <openstudio/model/SetpointManagerColdest_Impl.hpp>

#include <openstudio/model/CoilCoolingDXSingleSpeed.hpp>
#include <openstudio/model/CoilCoolingDXSingleSpeed_Impl.hpp>
#include <openstudio/model/CoilCoolingDXTwoSpeed.hpp>
#include <openstudio/model/CoilCoolingDXTwoSpeed_Impl.hpp>
#include <openstudio/model/CoilCoolingWater.hpp>
#include <openstudio/model/CoilCoolingWater_Impl.hpp>
#include <openstudio/model/CoilHeatingGas.hpp>
#include <openstudio/model/CoilHeatingGas_Impl.hpp>
#include <openstudio/model/CoilHeatingElectric.hpp>
#include <openstudio/model/CoilHeatingElectric_Impl.hpp>
#include <openstudio/model/CoilHeatingWater.hpp>
#include <openstudio/model/CoilHeatingWater_Impl.hpp>
#include <openstudio/model/ParentObject.hpp>
#include <openstudio/model/ParentObject_Impl.hpp>
#include <openstudio/model/Model.hpp>
#include <openstudio/model/Model_Impl.hpp>
#include <openstudio/model/Node.hpp>
#include <openstudio/model/Node_Impl.hpp>
#include <openstudio/model/Loop.hpp>
#include <openstudio/model/Loop_Impl.hpp>
#include <openstudio/model/Splitter.hpp>
#include <openstudio/model/Splitter_Impl.hpp>
#include <openstudio/model/Schedule.hpp>
#include <openstudio/model/Schedule_Impl.hpp>
#include <openstudio/model/Mixer.hpp>
#include <openstudio/model/Mixer_Impl.hpp>
#include <openstudio/model/PlantLoop.hpp>
#include <openstudio/model/PlantLoop_Impl.hpp>
#include <openstudio/model/AirLoopHVAC.hpp>
#include <openstudio/model/AirLoopHVAC_Impl.hpp>
#include <openstudio/model/AirLoopHVACDedicatedOutdoorAirSystem.hpp>
#include <openstudio/model/AirLoopHVACDedicatedOutdoorAirSystem_Impl.hpp>
#include <openstudio/model/ThermalZone.hpp>
#include <openstudio/model/ThermalZone_Impl.hpp>
#include <openstudio/model/HVACTemplates.hpp>
#include <openstudio/model/Component.hpp>
#include <openstudio/model/Component_Impl.hpp>
#include <openstudio/model/ComponentData.hpp>
#include <openstudio/model/ComponentData_Impl.hpp>
#include <openstudio/model/SwimmingPoolIndoor.hpp>
#include <openstudio/model/SwimmingPoolIndoor_Impl.hpp>

#include "../openstudio_qt_utils/Utilities.hpp"

#include <openstudio/energyplus/ForwardTranslator/ForwardTranslatePlantEquipmentOperationSchemes.hpp>

#include <openstudio/utilities/core/Assert.hpp>
#include <openstudio/utilities/core/Compare.hpp>
#include <openstudio/utilities/idd/OS_ComponentData_FieldEnums.hxx>

#include <map>

#include <QCoreApplication>
#include <QMessageBox>
#include <QTimer>
#include <QPushButton>
#include <QLabel>
#include <QLayout>
#include <QMutex>

// Switch log Level in one go
#define LOGLEVEL Trace

namespace openstudio {

const QString SHW = "SHW";
const QString REFRIGERATION = "REFRIGERATION";
const QString VRF = "VRF";

namespace {
// Asks which of a HeatPumpAirToWater's operation modes to place on `plantLoop`, preselecting the one
// suggested by the loop's sizing type. Returns none if the user cancels.
boost::optional<HeatPumpAirToWaterType> askHeatPumpAirToWaterMode(const model::PlantLoop& plantLoop, QWidget* parent) {
  QMessageBox message(parent);
  message.setWindowTitle(QCoreApplication::translate("openstudio::HVACLayoutController", "Air to Water Heat Pump"));
  message.setText(QCoreApplication::translate("openstudio::HVACLayoutController",
                                              "Which operation mode of this air to water heat pump should be placed on this loop?"));
  message.setInformativeText(QCoreApplication::translate(
    "openstudio::HVACLayoutController", "The other mode can be placed on another plant loop later by dragging it from the My Model tab."));
  QAbstractButton* heatingButton =
    message.addButton(QCoreApplication::translate("openstudio::HVACLayoutController", "Heating"), QMessageBox::AcceptRole);
  QAbstractButton* coolingButton =
    message.addButton(QCoreApplication::translate("openstudio::HVACLayoutController", "Cooling"), QMessageBox::AcceptRole);
  message.addButton(QMessageBox::Cancel);

  const auto suggested = suggestedHeatPumpAirToWaterMode(plantLoop);
  if (suggested && suggested.get() == HeatPumpAirToWaterType::Cooling) {
    message.setDefaultButton(qobject_cast<QPushButton*>(coolingButton));
  } else {
    message.setDefaultButton(qobject_cast<QPushButton*>(heatingButton));
  }

  message.exec();
  if (message.clickedButton() == heatingButton) {
    return HeatPumpAirToWaterType::Heating;
  }
  if (message.clickedButton() == coolingButton) {
    return HeatPumpAirToWaterType::Cooling;
  }
  return boost::none;
}
}  // namespace

HVACSystemsController::HVACSystemsController(bool isIP, const model::Model& model)
  : m_hvacSystemsView(new HVACSystemsView()), m_updateMutex(new QMutex()), m_model(model), m_isIP(isIP) {

  m_hvacLayoutController = std::make_shared<HVACLayoutController>(this);

  m_hvacControlsController = std::make_shared<HVACControlsController>(this);

  m_model.getImpl<model::detail::Model_Impl>()->addWorkspaceObject.connect<HVACSystemsController, &HVACSystemsController::onObjectAdded>(this);
  //connect(OSAppBase::instance(), &OSAppBase::workspaceObjectAdded, this, &HVACSystemsController::onObjectAdded, Qt::QueuedConnection);

  m_model.getImpl<model::detail::Model_Impl>()->removeWorkspaceObject.connect<HVACSystemsController, &HVACSystemsController::onObjectRemoved>(this);
  //connect(OSAppBase::instance(), &OSAppBase::workspaceObjectRemoved, this, &HVACSystemsController::onObjectRemoved, Qt::QueuedConnection);

  connect(m_hvacSystemsView->hvacToolbarView->addButton, &QPushButton::clicked, this, &HVACSystemsController::onAddSystemClicked);

  connect(m_hvacSystemsView->hvacToolbarView->copyButton, &QPushButton::clicked, this, &HVACSystemsController::onCopySystemClicked);

  connect(m_hvacSystemsView->hvacToolbarView->deleteButton, &QPushButton::clicked, this, &HVACSystemsController::onRemoveLoopClicked);

  connect(m_hvacSystemsView->hvacToolbarView->systemComboBox, static_cast<void (QComboBox::*)(int)>(&QComboBox::currentIndexChanged), this,
          &HVACSystemsController::onSystemComboBoxIndexChanged);

  connect(m_hvacSystemsView->hvacToolbarView->topologyViewButton, &QPushButton::clicked, this, &HVACSystemsController::onShowTopologyClicked);

  connect(m_hvacSystemsView->hvacToolbarView->controlsViewButton, &QPushButton::clicked, this, &HVACSystemsController::onShowControlsClicked);

  connect(m_hvacSystemsView->hvacToolbarView->gridViewButton, &QPushButton::clicked, this, &HVACSystemsController::onShowGridClicked);

  // connect initial loops to trigger a refresh of the system combo box
  auto airloops = m_model.getModelObjects<model::AirLoopHVAC>();
  std::sort(airloops.begin(), airloops.end(), WorkspaceObjectNameLess());
  for (const auto& loop : airloops) {
    // Trigger a full refresh if the airLoop name changes
    LOG(LOGLEVEL, "HVACSystemsController Ctor: Attaching name change for AirLoopHVAC " << loop.nameString());
    loop.getImpl<detail::IdfObject_Impl>()
      ->detail::IdfObject_Impl::onNameChange.connect<HVACSystemsController, &HVACSystemsController::repopulateSystemComboBox>(this);
  }

  auto plantloops = m_model.getModelObjects<model::PlantLoop>();
  std::sort(plantloops.begin(), plantloops.end(), WorkspaceObjectNameLess());
  for (const auto& loop : plantloops) {
    LOG(LOGLEVEL, "HVACSystemsController Ctor: Attaching name change for PlantLoop " << loop.nameString());
    loop.getImpl<detail::IdfObject_Impl>()
      ->detail::IdfObject_Impl::onNameChange.connect<HVACSystemsController, &HVACSystemsController::repopulateSystemComboBox>(this);
  }

  for (const auto& doas : m_model.getModelObjects<model::AirLoopHVACDedicatedOutdoorAirSystem>()) {
    LOG(LOGLEVEL, "HVACSystemsController Ctor: Attaching name change for AirLoopHVACDedicatedOutdoorAirSystem " << doas.nameString());
    doas.getImpl<detail::IdfObject_Impl>()
      ->detail::IdfObject_Impl::onNameChange.connect<HVACSystemsController, &HVACSystemsController::repopulateSystemComboBox>(this);
  }

  updateLater();
}

HVACSystemsController::~HVACSystemsController() {
  delete m_hvacSystemsView;

  delete m_updateMutex;
}

void HVACSystemsController::clearSceneSelection() {
  if (m_hvacLayoutController) {
    m_hvacLayoutController->clearSceneSelection();
  }
}

QString HVACSystemsController::currentHandle() const {
  return m_currentHandle;
}

void HVACSystemsController::setCurrentHandle(const QString& handle) {
  m_currentHandle = handle;

  updateLater();
}

model::Model HVACSystemsController::model() const {
  return m_model;
}

void HVACSystemsController::repopulateSystemComboBox() {

  LOG(LOGLEVEL, "repopulateSystemComboBox() called");

  QComboBox* systemComboBox = m_hvacSystemsView->hvacToolbarView->systemComboBox;
  bool signalsAlreadyBlocked = systemComboBox->signalsBlocked();

  // If not already blocked, we do it
  if (!signalsAlreadyBlocked) {
    // we want to avoid onSystemComboBoxIndexChanged that triggers setCurrentHandle With triggers update
    // which will retrigger this very function...
    systemComboBox->blockSignals(true);
  }

  // Repopulate
  systemComboBox->clear();

  // Populate system combo box
  auto airloops = m_model.getModelObjects<model::AirLoopHVAC>();
  std::sort(airloops.begin(), airloops.end(), WorkspaceObjectNameLess());
  for (const auto& loop : airloops) {

    systemComboBox->addItem(QString::fromStdString(loop.nameString()), toQString(loop.handle()));
  }

  // Dedicated Outdoor Air Systems come right after the AirLoopHVACs they serve
  auto doases = m_model.getModelObjects<model::AirLoopHVACDedicatedOutdoorAirSystem>();
  std::sort(doases.begin(), doases.end(), WorkspaceObjectNameLess());
  for (const auto& doas : doases) {
    systemComboBox->addItem(QString::fromStdString(doas.nameString()), toQString(doas.handle()));
  }

  auto plantloops = m_model.getModelObjects<model::PlantLoop>();
  std::sort(plantloops.begin(), plantloops.end(), WorkspaceObjectNameLess());
  for (const auto& loop : plantloops) {
    systemComboBox->addItem(QString::fromStdString(loop.nameString()), toQString(loop.handle()));
  }

  // TODO: When addressing issue #961 - HVAC Toolbar review, that's where you start
  systemComboBox->addItem(tr("Service Hot Water"), SHW);
  systemComboBox->addItem(tr("Refrigeration"), REFRIGERATION);
  systemComboBox->addItem(tr("VRF"), VRF);

  // Set system combo box current index
  QString handle = currentHandle();
  if (handle == SHW || m_model.getModelObject<model::WaterUseConnections>(toUUID(handle))) {
    int index = systemComboBox->findData(SHW);

    OS_ASSERT(index >= 0);

    systemComboBox->setCurrentIndex(index);
  } else if (handle == REFRIGERATION) {
    int index = systemComboBox->findData(REFRIGERATION);

    OS_ASSERT(index >= 0);

    systemComboBox->setCurrentIndex(index);
  } else if (handle == VRF) {
    int index = systemComboBox->findData(VRF);

    OS_ASSERT(index >= 0);

    systemComboBox->setCurrentIndex(index);
  } else {
    int index = systemComboBox->findData(handle);

    if (index >= 0) {
      systemComboBox->setCurrentIndex(index);
    } else {
      systemComboBox->setCurrentIndex(systemComboBox->findData(SHW));
    }
  }

  // Release if needed
  if (!signalsAlreadyBlocked) {
    // Don't forget to renable both the combobox AND the HVACSystemsController!
    systemComboBox->blockSignals(false);
  }
}

void HVACSystemsController::update() {
  if (!m_updateMutex->tryLock()) {
    return;
  }

  if (m_dirty) {
    model::OptionalModelObject mo;
    OSAppBase::instance()->currentDocument()->mainRightColumnController()->inspectModelObject(mo, false);

    // Remove old stuff

    QComboBox* systemComboBox = m_hvacSystemsView->hvacToolbarView->systemComboBox;

    LOG(LOGLEVEL, "update() called");
    systemComboBox->blockSignals(true);

    // Repopulate
    repopulateSystemComboBox();

    // Show layout
    QString handle = currentHandle();

    // Show Controls, to avoid still displaying the name of a previously selected "Water Use Connection" object for eg
    m_hvacSystemsView->hvacToolbarView->showControls(true);
    // Display all individual buttons in case they have been hidden before and re-enable them
    m_hvacSystemsView->hvacToolbarView->resetAllIndividualControlButtons();

    m_hvacLayoutController.reset();
    m_hvacControlsController.reset();
    m_refrigerationController.reset();
    m_vrfController.reset();

    OSAppBase::instance()->processEvents();

    if (handle == REFRIGERATION) {

      m_hvacSystemsView->hvacToolbarView->controlsViewButton->hide();

      if (m_hvacSystemsView->hvacToolbarView->topologyViewButton->isChecked()) {
        m_refrigerationController = std::make_shared<RefrigerationController>();

        m_hvacSystemsView->mainViewSwitcher->setView(m_refrigerationController->refrigerationView());

        connect(m_hvacSystemsView->hvacToolbarView->zoomInButton, &QPushButton::clicked, m_refrigerationController->refrigerationView(),
                &RefrigerationView::zoomIn);
        connect(m_hvacSystemsView->hvacToolbarView->zoomOutButton, &QPushButton::clicked, m_refrigerationController->refrigerationView(),
                &RefrigerationView::zoomOut);

      } else if (m_hvacSystemsView->hvacToolbarView->gridViewButton->isChecked()) {
        // m_hvacSystemsView->hvacToolbarView->zoomInButton->setEnabled(false);
        // m_hvacSystemsView->hvacToolbarView->zoomOutButton->setEnabled(false);

        m_hvacSystemsView->hvacToolbarView->hideAddCopyDeleteButtons();
        m_hvacSystemsView->hvacToolbarView->hideZoomButtons();

        m_refrigerationGridController = std::make_shared<RefrigerationGridController>(m_isIP, m_model);

        connect(this, &HVACSystemsController::toggleUnitsClicked, m_refrigerationGridController->refrigerationGridView(),
                &RefrigerationGridView::toggleUnitsClicked);

        connect(this, &HVACSystemsController::toggleUnitsClicked, this, &HVACSystemsController::toggleUnits);

        m_hvacSystemsView->mainViewSwitcher->setView(m_refrigerationGridController->refrigerationGridView());
      } else {
        // Not allowed
        // TODO: should we automatically switch to the topologyView?
        m_hvacSystemsView->hvacToolbarView->controlsViewButton->show();  // Make it clearer that's the tab you're on
        m_hvacControlsController = std::make_shared<HVACControlsController>(this);

        m_hvacSystemsView->mainViewSwitcher->setView(m_hvacControlsController->noControlsView());
      }
    } else if (handle == VRF) {

      m_hvacSystemsView->hvacToolbarView->controlsViewButton->hide();
      m_hvacSystemsView->hvacToolbarView->gridViewButton->hide();

      if (m_hvacSystemsView->hvacToolbarView->topologyViewButton->isChecked()) {
        m_vrfController = std::make_shared<VRFController>();

        m_hvacSystemsView->mainViewSwitcher->setView(m_vrfController->vrfView());

        connect(m_hvacSystemsView->hvacToolbarView->zoomInButton, &QPushButton::clicked, m_vrfController->vrfView(), &VRFView::zoomIn);
        connect(m_hvacSystemsView->hvacToolbarView->zoomOutButton, &QPushButton::clicked, m_vrfController->vrfView(), &VRFView::zoomOut);

      } else if (m_hvacSystemsView->hvacToolbarView->gridViewButton->isChecked()) {
        // Not allowed: Refrigeration only on Refrigeration tab
        m_refrigerationController = std::make_shared<RefrigerationController>();
        m_hvacSystemsView->hvacToolbarView->gridViewButton->show();  // Make it clearer that's the tab you're on
        m_hvacSystemsView->mainViewSwitcher->setView(m_refrigerationController->noRefrigerationView());
      } else {
        m_hvacControlsController = std::make_shared<HVACControlsController>(this);
        m_hvacSystemsView->hvacToolbarView->controlsViewButton->show();  // Make it clearer that's the tab you're on
        m_hvacSystemsView->mainViewSwitcher->setView(m_hvacControlsController->noControlsView());
      }
    } else  // NOT VRF NOR REFRIGERATION
    {
      m_hvacSystemsView->hvacToolbarView->gridViewButton->hide();

      const bool isDOAS = currentDOAS().has_value();
      const bool isSHW = (!isDOAS && !currentLoop().has_value());
      if (isSHW || isDOAS) {
        // Only Layout for SHW and DOAS
        m_hvacSystemsView->hvacToolbarView->controlsViewButton->hide();
      }
      if (isDOAS) {
        // TODO: copying a DOAS needs its outdoor air system cloned too, see #798
        m_hvacSystemsView->hvacToolbarView->copyButton->hide();
      }

      if (m_hvacSystemsView->hvacToolbarView->topologyViewButton->isChecked()) {
        m_hvacLayoutController = std::make_shared<HVACLayoutController>(this);
        m_hvacSystemsView->mainViewSwitcher->setView(m_hvacLayoutController->hvacGraphicsView());

        OSAppBase::instance()->currentDocument()->mainRightColumnController()->mainRightColumnView()->setCurrentId(
          MainRightColumnController::LIBRARY);
      } else if (m_hvacSystemsView->hvacToolbarView->gridViewButton->isChecked()) {
        // Not allowed: Refrigeration only on Refrigeration tab
        m_refrigerationController = std::make_shared<RefrigerationController>();

        m_hvacSystemsView->mainViewSwitcher->setView(m_refrigerationController->noRefrigerationView());
      } else {
        m_hvacControlsController = std::make_shared<HVACControlsController>(this);

        m_hvacSystemsView->hvacToolbarView->hideZoomButtons();
        // m_hvacSystemsView->hvacToolbarView->zoomInButton->setEnabled(false);
        // m_hvacSystemsView->hvacToolbarView->zoomOutButton->setEnabled(false);

        if (isSHW || isDOAS) {
          m_hvacSystemsView->hvacToolbarView->controlsViewButton->show();  // Make it clearer that's the tab you're on
          m_hvacSystemsView->mainViewSwitcher->setView(m_hvacControlsController->noControlsView());
        } else if ((currentLoop()->optionalCast<model::AirLoopHVAC>())) {
          m_hvacSystemsView->mainViewSwitcher->setView(m_hvacControlsController->hvacAirLoopControlsView());

          OSAppBase::instance()->currentDocument()->mainRightColumnController()->mainRightColumnView()->setCurrentId(
            MainRightColumnController::MY_MODEL);
        } else if ((currentLoop()->optionalCast<model::PlantLoop>())) {
          // If a PlantLoop, HVACPlantLoopControlsView
          m_hvacSystemsView->mainViewSwitcher->setView(m_hvacControlsController->hvacPlantLoopControlsView());

          OSAppBase::instance()->currentDocument()->mainRightColumnController()->mainRightColumnView()->setCurrentId(
            MainRightColumnController::MY_MODEL);
        } else {
          OS_ASSERT(false);
        }
      }
    }

    systemComboBox->blockSignals(false);

    m_dirty = false;
  }

  m_updateMutex->unlock();
}

void HVACSystemsController::updateLater() {
  m_dirty = true;

  QTimer::singleShot(0, this, &HVACSystemsController::update);
}

HVACSystemsView* HVACSystemsController::hvacSystemsView() const {
  return m_hvacSystemsView;
}

std::shared_ptr<HVACLayoutController> HVACSystemsController::hvacLayoutController() const {
  return m_hvacLayoutController;
}

std::shared_ptr<HVACControlsController> HVACSystemsController::hvacControlsController() const {
  return m_hvacControlsController;
}

std::vector<IddObjectType> HVACSystemsController::systemComboBoxTypes() const {
  std::vector<IddObjectType> types;

  types.push_back(model::AirLoopHVAC::iddObjectType());
  types.push_back(model::AirLoopHVACDedicatedOutdoorAirSystem::iddObjectType());
  types.push_back(model::PlantLoop::iddObjectType());

  return types;
}

void HVACSystemsController::onObjectAdded(const WorkspaceObject& workspaceObject, const openstudio::IddObjectType& /*type*/,
                                          const openstudio::UUID& /*uuid*/) {
  std::vector<IddObjectType> types = systemComboBoxTypes();

  auto newObjectIddType = workspaceObject.cast<model::ModelObject>().iddObjectType();
  if (std::find(types.begin(), types.end(), newObjectIddType) != types.end()) {
    updateLater();
  }

  // If it's a Loop or a DOAS, we trigger a repopulation of the System Combobox upon name change
  if ((newObjectIddType == model::PlantLoop::iddObjectType()) || (newObjectIddType == model::AirLoopHVAC::iddObjectType())
      || (newObjectIddType == model::AirLoopHVACDedicatedOutdoorAirSystem::iddObjectType())) {
    LOG(LOGLEVEL, "onObjectAdded: Attaching name change for " << workspaceObject.briefDescription());
    workspaceObject.getImpl<detail::IdfObject_Impl>()
      ->detail::IdfObject_Impl::onNameChange.connect<HVACSystemsController, &HVACSystemsController::repopulateSystemComboBox>(this);
  }
}

void HVACSystemsController::onObjectRemoved(const WorkspaceObject& workspaceObject, const openstudio::IddObjectType& /*type*/,
                                            const openstudio::UUID& /*uuid*/) {
  std::vector<IddObjectType> types = systemComboBoxTypes();

  if (std::find(types.begin(), types.end(), workspaceObject.cast<model::ModelObject>().iddObjectType()) != types.end()) {
    updateLater();
  }
}

void HVACSystemsController::onObjectChanged() {}

void HVACSystemsController::toggleUnits(bool displayIP) {
  m_isIP = displayIP;
}

void HVACLayoutController::addLibraryObjectToTopLevel(const OSItemId& itemId) {
  model::OptionalModelObject object = OSAppBase::instance()->currentDocument()->getModelObject(itemId);

  if (object) {
    if (OSAppBase::instance()->currentDocument()->fromComponentLibrary(itemId)) {
      if (boost::optional<model::WaterUseConnections> waterUseConnections = object->optionalCast<model::WaterUseConnections>()) {
        waterUseConnections->clone(m_hvacSystemsController->model());

        return;
      }
    }
  }

  QMessageBox message(m_hvacSystemsController->hvacSystemsView());

  message.setText("The selected component is not allowed at this location.");

  message.exec();
}

void HVACLayoutController::addLibraryObjectToModelNode(const OSItemId& itemId, model::HVACComponent& comp) {
  model::OptionalModelObject object;
  bool remove = false;
  auto doc = OSAppBase::instance()->currentDocument();

  object = doc->getModelObject(itemId);
  if (object) {
    if (!doc->fromModel(itemId)) {
      model::ModelObject original = object.get();
      object = object->clone(comp.model());
      fixupClonedReferences(original, object.get());
      remove = true;
    }
  }

  if (auto component = doc->getComponent(itemId)) {
    // Ugly hack to avoid the component being treated as a resource.
    component->componentData().setString(OS_ComponentDataFields::UUID, toString(createUUID()));
    if (auto componentData = comp.model().insertComponent(component.get())) {
      object = componentData->primaryComponentObject();
      remove = true;
    }
  }

  if (!object) {
    return;
  }

  bool added = false;

  if (boost::optional<model::HeatPumpAirToWater> heatPump = object->optionalCast<model::HeatPumpAirToWater>()) {
    // The wrapper can't be placed on a loop itself: one of its heating/cooling operation modes goes there instead
    if (boost::optional<model::PlantLoop> plant = comp.plantLoop()) {
      boost::optional<HeatPumpAirToWaterType> mode = askHeatPumpAirToWaterMode(plant.get(), m_hvacSystemsController->hvacSystemsView());
      if (!mode) {
        if (remove) {
          object->remove();
        }
        return;
      }
      added = addHeatPumpAirToWaterModeToLoop(heatPump.get(), mode.get(), comp);
    }
  } else if (boost::optional<model::HVACComponent> hvacComponent = object->optionalCast<model::HVACComponent>()) {
    if (boost::optional<model::Node> node = comp.optionalCast<model::Node>()) {
      // Note: Julien Marrec, 2018-01-04
      // When you have a WaterToWaterComponent that has a tertiaryPlantLoop, you should override the addToNode method
      // to call addToTertiaryNode when needed. This will work with addSupplyBranchForComponent (etc) too
      // Take a look at CentralHeatPumpSystem::addToNode (and CentralHeatPumpSystem::addToTertiaryNode) for an actual example
      auto zone = hvacComponent->optionalCast<model::ThermalZone>();
      if (zone) {
        added = zone->multiAddToNode(node.get());
      } else {
        added = hvacComponent->addToNode(node.get());
      }
    } else if (boost::optional<model::Splitter> splitter = comp.optionalCast<model::Splitter>()) {
      if (boost::optional<model::PlantLoop> plant = splitter->plantLoop()) {
        if (plant->supplyComponent(splitter->handle())) {
          added = plant->addSupplyBranchForComponent(hvacComponent.get());
        } else if (plant->demandComponent(splitter->handle())) {
          added = plant->addDemandBranchForComponent(hvacComponent.get());
        }
      } else if (boost::optional<model::AirLoopHVAC> airLoop = splitter->airLoopHVAC()) {
        if (boost::optional<model::ThermalZone> zone = object->optionalCast<model::ThermalZone>()) {
          added = airLoop->multiAddBranchForZone(zone.get());
        }
      }
    }
  } else if (boost::optional<model::WaterUseEquipment> waterUseEquipment = object->optionalCast<model::WaterUseEquipment>()) {
    if (boost::optional<model::WaterUseConnections> waterUseConnections = comp.optionalCast<model::WaterUseConnections>()) {
      added = waterUseConnections->addWaterUseEquipment(waterUseEquipment.get());
    }
  } else if (boost::optional<model::WaterUseEquipmentDefinition> waterUseEquipmentDefinition =
               object->optionalCast<model::WaterUseEquipmentDefinition>()) {
    if (boost::optional<model::WaterUseConnections> waterUseConnections = comp.optionalCast<model::WaterUseConnections>()) {
      model::WaterUseEquipment waterUseEquipment(waterUseEquipmentDefinition.get());
      waterUseEquipment.resetFlowRateFractionSchedule();

      added = waterUseConnections->addWaterUseEquipment(waterUseEquipment);
    }
  }

  if (!added) {
    if (remove) {
      object->remove();
    }

    QMessageBox message(m_hvacSystemsController->hvacSystemsView());
    message.setText("The selected component is not allowed at this location.");
    message.exec();
    return;
  }

  if (object->iddObjectType() == openstudio::IddObjectType::OS_SwimmingPool_Indoor) {

    // Do not set parent on purpose (`m_hvacSystemsController->hvacSystemsView()`)
    SwimmingPoolIndoorFloorSurfaceDialog floorSurfaceDialog(object->cast<model::SwimmingPoolIndoor>());
    floorSurfaceDialog.exec();
    if (floorSurfaceDialog.result() == QDialog::Accepted) {
      // auto sf_ = floorSurfaceDialog.floorSurface();
      // [[maybe_unused]] auto name = sf_->nameString();
      // LOG_FREE(Debug, "temp", name);
    } else {
      object->remove();
    }
  }
}

boost::optional<model::Loop> HVACSystemsController::currentLoop() const {
  return m_model.getModelObject<model::Loop>(toUUID(m_currentHandle));
}

boost::optional<model::AirLoopHVACDedicatedOutdoorAirSystem> HVACSystemsController::currentDOAS() const {
  return m_model.getModelObject<model::AirLoopHVACDedicatedOutdoorAirSystem>(toUUID(m_currentHandle));
}

void HVACLayoutController::removeModelObject(model::ModelObject& modelObject) {
  if (modelObject.handle().isNull()) {
    return;
  }

  model::OptionalModelObject mo;

  OSAppBase::instance()->currentDocument()->mainRightColumnController()->inspectModelObject(mo, false);

  boost::optional<model::Loop> loop = m_hvacSystemsController->currentLoop();

  if (removeHeatPumpAirToWaterModeFromLoop(modelObject)) {
    return;
  }

  // On a DOAS, removing a served air loop only takes it off the DOAS
  if (boost::optional<model::AirLoopHVACDedicatedOutdoorAirSystem> doas = m_hvacSystemsController->currentDOAS()) {
    if (boost::optional<model::AirLoopHVAC> airLoop = modelObject.optionalCast<model::AirLoopHVAC>()) {
      doas->removeAirLoop(airLoop.get());
      return;
    }
  }

  // A DOAS supplies its air loops through their outdoor air systems (the forward translator requires one): removing it
  // takes the air loop off the DOAS, after confirmation
  if (boost::optional<model::AirLoopHVACOutdoorAirSystem> oaSystem = modelObject.optionalCast<model::AirLoopHVACOutdoorAirSystem>()) {
    if (boost::optional<model::AirLoopHVAC> airLoop = oaSystem->airLoopHVAC()) {
      if (boost::optional<model::AirLoopHVACDedicatedOutdoorAirSystem> doas = airLoop->airLoopHVACDedicatedOutdoorAirSystem()) {
        const QMessageBox::StandardButton answer =
          QMessageBox::question(m_hvacSystemsController->hvacSystemsView(), tr("Remove Outdoor Air System"),
                                tr("%1 is served by %2, which needs its outdoor air system.\n\nRemove %1 from %2 and delete its outdoor air system?")
                                  .arg(QString::fromStdString(airLoop->nameString()), QString::fromStdString(doas->nameString())),
                                QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
        if (answer != QMessageBox::Yes) {
          return;
        }
        doas->removeAirLoop(airLoop.get());
      }
    }
  }

  if (loop) {
    if (boost::optional<model::WaterToWaterComponent> comp = modelObject.optionalCast<model::WaterToWaterComponent>()) {
      boost::optional<model::PlantLoop> plant = comp->plantLoop();
      boost::optional<model::PlantLoop> secondaryPlant = comp->secondaryPlantLoop();
      boost::optional<model::PlantLoop> tertiaryPlant = comp->tertiaryPlantLoop();

      // If it's on at least two plantLoops, we disconnect it from the current loop only (instead of deleting) and return
      if (plant ? (secondaryPlant || tertiaryPlant) : (secondaryPlant && tertiaryPlant)) {
        if (plant) {
          if (plant.get() == loop.get()) {
            comp->removeFromPlantLoop();
            return;
          }
        }
        if (secondaryPlant) {
          if (secondaryPlant.get() == loop.get()) {
            comp->removeFromSecondaryPlantLoop();
            return;
          }
        }
        if (tertiaryPlant) {
          if (tertiaryPlant.get() == loop.get()) {
            comp->removeFromTertiaryPlantLoop();
            return;
          }
        }
      }
    } else if (boost::optional<model::WaterToAirComponent> comp = modelObject.optionalCast<model::WaterToAirComponent>()) {
      boost::optional<model::PlantLoop> plant = comp->plantLoop();
      boost::optional<model::AirLoopHVAC> airLoop = comp->airLoopHVAC();

      if (plant && airLoop) {
        if (plant.get() == loop.get()) {
          comp->removeFromPlantLoop();

          return;
        }
        if (airLoop.get() == loop.get()) {
          comp->removeFromAirLoopHVAC();

          return;
        }
      }
    } else if (boost::optional<model::ThermalZone> comp = modelObject.optionalCast<model::ThermalZone>()) {
      boost::optional<model::AirLoopHVAC> airLoop = comp->airLoopHVAC();

      if (airLoop) {
        airLoop->removeBranchForZone(comp.get());

        return;
      }
    }
  }

  modelObject.remove();
}

void HVACLayoutController::goToOtherLoop(model::ModelObject& modelObject) {
  if (boost::optional<model::WaterUseConnections> waterUseConnections = modelObject.optionalCast<model::WaterUseConnections>()) {
    if (boost::optional<model::Loop> loop = waterUseConnections->loop()) {
      goToOtherLoop(loop.get());
    }

    return;
  }

  if (boost::optional<model::Loop> loop = modelObject.optionalCast<model::Loop>()) {
    m_hvacSystemsController->setCurrentHandle(toQString(loop->handle()));

    return;
  }

  // From the outboard nodes of an air loop served by a DOAS
  if (boost::optional<model::AirLoopHVACDedicatedOutdoorAirSystem> doas = modelObject.optionalCast<model::AirLoopHVACDedicatedOutdoorAirSystem>()) {
    m_hvacSystemsController->setCurrentHandle(toQString(doas->handle()));

    return;
  }

  boost::optional<model::Loop> t_currentLoop = m_hvacSystemsController->currentLoop();

  if (t_currentLoop) {
    if (boost::optional<model::WaterToAirComponent> comp = modelObject.optionalCast<model::WaterToAirComponent>()) {
      if (t_currentLoop->optionalCast<model::AirLoopHVAC>()) {
        if (boost::optional<model::PlantLoop> plantLoop = comp->plantLoop()) {
          m_hvacSystemsController->setCurrentHandle(toQString(plantLoop->handle()));
        }

        return;
      } else {  // always true if not an AirLoopHVAC:  if (t_currentLoop->optionalCast<model::PlantLoop>())
        if (boost::optional<model::AirLoopHVAC> airLoopHVAC = comp->airLoopHVAC()) {
          m_hvacSystemsController->setCurrentHandle(toQString(airLoopHVAC->handle()));
        }

        return;
      }
    }

    if (boost::optional<model::WaterToWaterComponent> comp = modelObject.optionalCast<model::WaterToWaterComponent>()) {
      boost::optional<model::PlantLoop> primaryPlantLoop = comp->plantLoop();
      boost::optional<model::PlantLoop> secondaryPlantLoop = comp->secondaryPlantLoop();

      // From primary, go to secondary
      if (primaryPlantLoop) {
        if (t_currentLoop.get() == primaryPlantLoop.get()) {
          if (secondaryPlantLoop) {
            m_hvacSystemsController->setCurrentHandle(toQString(secondaryPlantLoop->handle()));

            return;
          }
        }
      }

      // From secondary, go to primary
      if (secondaryPlantLoop) {
        if (t_currentLoop.get() == secondaryPlantLoop.get()) {
          if (primaryPlantLoop) {
            m_hvacSystemsController->setCurrentHandle(toQString(primaryPlantLoop->handle()));

            return;
          }
        }
      }

      // From tertiary, go to either primary or secondary, whichever is on the other side
      // eg if tertiary = supply => go to secondary (demand)
      //    if tertiary = demand => go to primary (supply)
      boost::optional<model::PlantLoop> tertiaryPlantLoop = comp->tertiaryPlantLoop();

      if (tertiaryPlantLoop) {

        if (t_currentLoop.get() == tertiaryPlantLoop.get()) {

          // If the comp is on the supply side of the current=tertiary loop
          // Jump to the demand side of the other loop, that is secondaryLoop
          if (tertiaryPlantLoop->supplyComponent(comp->handle())) {
            if (secondaryPlantLoop) {
              m_hvacSystemsController->setCurrentHandle(toQString(secondaryPlantLoop->handle()));
              return;
            }
          }

          // Else it's on the demand side, so jump to primary=supply
          else {
            if (primaryPlantLoop) {
              m_hvacSystemsController->setCurrentHandle(toQString(primaryPlantLoop->handle()));
              return;
            }
          }
        }  // End if currentLoop = loop

      }  // End if tertiaryPlantLoop()
    }
  }
}

void HVACSystemsController::addToModel(AddToModelEnum addToModelEnum) {
  boost::optional<model::Loop> loop;

  switch (addToModelEnum) {
    case ADDTOMODEL_AIRLOOPHVAC: {
      model::AirLoopHVAC airLoopHVAC(m_model);

      loop = airLoopHVAC;

      break;
    }
    case ADDTOMODEL_DUAL_AIRLOOPHVAC: {
      model::AirLoopHVAC airLoopHVAC(m_model, true);

      loop = airLoopHVAC;

      break;
    }
    case ADDTOMODEL_DOAS: {
      // An outdoor air system on no air loop, wrapped by the DOAS. Its ControllerOutdoorAir is required but not translated
      model::ControllerOutdoorAir controllerOutdoorAir(m_model);
      model::AirLoopHVACOutdoorAirSystem oaSystem(m_model, controllerOutdoorAir);
      model::AirLoopHVACDedicatedOutdoorAirSystem doas(oaSystem);

      // Not a Loop: select it directly
      m_currentHandle = toQString(doas.handle());

      break;
    }
    case ADDTOMODEL_PLANTLOOP: {
      model::PlantLoop plantLoop(m_model);

      loop = plantLoop;

      break;
    }
    case ADDTOMODEL_SHWLOOP: {
      loop = model::addSHWLoop(m_model);

      // issue #831
      for (auto component : loop->supplyComponents()) {
        if (boost::optional<model::WaterHeaterMixed> waterHeader = component.optionalCast<model::WaterHeaterMixed>()) {
          model::WaterHeaterSizing waterHeaterSizing = waterHeader->waterHeaterSizing();
          if (waterHeaterSizing.designMode() && waterHeaterSizing.designMode().get() == "PeakDraw") {
            if (!waterHeaterSizing.timeforTankRecovery() || waterHeaterSizing.timeforTankRecovery().get() == 0) {
              waterHeaterSizing.setTimeforTankRecovery(1);
            }
          }
        }
      }
      break;
    }
    case ADDTOMODEL_SYSTEM_TYPE_3: {
      loop = model::addSystemType3(m_model);
      break;
    }
    case ADDTOMODEL_SYSTEM_TYPE_4: {
      loop = model::addSystemType4(m_model);
      break;
    }
    case ADDTOMODEL_SYSTEM_TYPE_5: {
      loop = model::addSystemType5(m_model);
      break;
    }
    case ADDTOMODEL_SYSTEM_TYPE_6: {
      loop = model::addSystemType6(m_model);
      break;
    }
    case ADDTOMODEL_SYSTEM_TYPE_7: {
      loop = model::addSystemType7(m_model);
      break;
    }
    case ADDTOMODEL_SYSTEM_TYPE_8: {
      loop = model::addSystemType8(m_model);
      break;
    }
    case ADDTOMODEL_SYSTEM_TYPE_9: {
      loop = model::addSystemType9(m_model);
      break;
    }
    case ADDTOMODEL_SYSTEM_TYPE_10: {
      loop = model::addSystemType10(m_model);
      break;
    }
    default:
      break;
  }

  if (loop) {
    m_currentHandle = toQString(loop->handle());
  }
}

void HVACSystemsController::onShowTopologyClicked() {
  updateLater();
}

void HVACSystemsController::onShowControlsClicked() {
  updateLater();
}

void HVACSystemsController::onShowGridClicked() {
  updateLater();
}

void HVACSystemsController::onAddSystemClicked() {
  LoopLibraryDialog loopLibraryDialog(m_hvacSystemsView);

  loopLibraryDialog.exec();

  if (loopLibraryDialog.result() == QDialog::Accepted) {
    addToModel(loopLibraryDialog.addToModelEnum().get());
  }

  // Temporary hack to test refrigeration grid view
  //m_hvacLayoutController->refrigerationController()->refrigerationSystemListController()->createNewSystem();
}

void HVACSystemsController::onSystemComboBoxIndexChanged(int i) {
  QString handle = m_hvacSystemsView->hvacToolbarView->systemComboBox->itemData(i).toString();

  setCurrentHandle(handle);
}

void HVACSystemsController::onCopySystemClicked() {
  auto loop = currentLoop();
  if (loop) {
    auto clone = loop->clone(loop->model());
    fixupClonedReferences(loop.get(), clone);
    setCurrentHandle(toQString(clone.handle()));
  }
}

void HVACSystemsController::onRemoveLoopClicked() {
  if (boost::optional<model::AirLoopHVACDedicatedOutdoorAirSystem> doas = currentDOAS()) {
    QComboBox* chooser = m_hvacSystemsView->hvacToolbarView->systemComboBox;

    int i = chooser->findData(toQString(doas->handle()));

    setCurrentHandle(chooser->itemData(i == 0 ? 1 : i - 1).toString());

    // Also removes its AirLoopHVACOutdoorAirSystem and the equipment on it
    doas->remove();

    return;
  }

  if (boost::optional<model::Loop> loop = currentLoop()) {
    if (loop->handle().isNull()) {
      return;
    }

    QComboBox* chooser = m_hvacSystemsView->hvacToolbarView->systemComboBox;

    int i = chooser->findData(toQString(loop->handle()));

    if (i == 0) {
      setCurrentHandle(chooser->itemData(1).toString());
    } else {
      setCurrentHandle(chooser->itemData(i - 1).toString());
    }

    // Otherwise the DOAS keeps an empty entry for it
    if (boost::optional<model::AirLoopHVAC> airLoop = loop->optionalCast<model::AirLoopHVAC>()) {
      if (boost::optional<model::AirLoopHVACDedicatedOutdoorAirSystem> doas = airLoop->airLoopHVACDedicatedOutdoorAirSystem()) {
        doas->removeAirLoop(airLoop.get());
      }
    }

    loop->remove();
  }
}

void HVACLayoutController::onModelObjectSelected(model::OptionalModelObject& modelObject, bool readOnly) {
  if (modelObject) {
    if (boost::optional<model::WaterUseConnections> waterUseConnections = modelObject->optionalCast<model::WaterUseConnections>()) {
      m_hvacSystemsController->setCurrentHandle(toQString(waterUseConnections->handle()));
    } else {
      OSAppBase::instance()->currentDocument()->mainRightColumnController()->inspectModelObject(modelObject, readOnly);
    }
  } else {
    OSAppBase::instance()->currentDocument()->mainRightColumnController()->inspectModelObject(modelObject, readOnly);
  }
}

HVACControlsController::HVACControlsController(HVACSystemsController* hvacSystemsController)
  : m_hvacAirLoopControlsView(new HVACAirLoopControlsView()),
    m_hvacPlantLoopControlsView(new HVACPlantLoopControlsView()),
    m_noControlsView(new NoControlsView()),
    m_hvacSystemsController(hvacSystemsController) {
  updateLater();
}

HVACControlsController::~HVACControlsController() {
  delete m_hvacAirLoopControlsView;
  delete m_hvacPlantLoopControlsView;
  delete m_noControlsView;
  delete m_mechanicalVentilationView;
  delete m_singleZoneSPMView;
  delete m_noSupplyAirTempControlView;
  delete m_noMechanicalVentilationView;
  delete m_systemAvailabilityDropZone;
  delete m_supplyAirTempScheduleDropZone;
  delete m_availabilityManagerDropZone;
  delete m_followOATempSPMView;
  delete m_followGroundTempSPMView;
  delete m_oaResetSPMView;
  delete m_systemNodeResetSPMView;
  delete m_warmestColdestSPMView;
  delete m_airLoopHVACUnitaryHeatPumpAirToAirControlView;
  delete m_scheduledSPMView;
}

boost::optional<model::AirLoopHVAC> HVACControlsController::airLoopHVAC() const {
  if (boost::optional<model::Loop> loop = m_hvacSystemsController->currentLoop()) {
    return loop->optionalCast<model::AirLoopHVAC>();
  }
  return boost::none;
}

boost::optional<model::PlantLoop> HVACControlsController::plantLoop() const {
  if (boost::optional<model::Loop> loop = m_hvacSystemsController->currentLoop()) {
    return loop->optionalCast<model::PlantLoop>();
  }
  return boost::none;
}

HVACAirLoopControlsView* HVACControlsController::hvacAirLoopControlsView() const {
  return m_hvacAirLoopControlsView;
}

HVACPlantLoopControlsView* HVACControlsController::hvacPlantLoopControlsView() const {
  return m_hvacPlantLoopControlsView;
}

NoControlsView* HVACControlsController::noControlsView() const {
  return m_noControlsView;
}

void HVACControlsController::update() {
  if (m_dirty) {

    // If we're looking at an AirLoopHVAC
    if (boost::optional<model::AirLoopHVAC> t_airLoopHVAC = airLoopHVAC()) {

      m_hvacAirLoopControlsView->setUpdatesEnabled(false);

      delete m_mechanicalVentilationView;
      delete m_singleZoneSPMView;
      delete m_noSupplyAirTempControlView;
      delete m_noMechanicalVentilationView;
      delete m_systemAvailabilityDropZone;
      delete m_supplyAirTempScheduleDropZone;
      delete m_availabilityManagerDropZone;
      delete m_followOATempSPMView;
      delete m_followGroundTempSPMView;
      delete m_oaResetSPMView;
      delete m_systemNodeResetSPMView;
      delete m_warmestColdestSPMView;
      delete m_scheduledSPMView;
      delete m_airLoopHVACUnitaryHeatPumpAirToAirControlView;

      m_hvacAirLoopControlsView->nightCycleComboBox->setEnabled(false);

      QString title;
      title.append(QString::fromStdString(t_airLoopHVAC->nameString()));
      m_hvacAirLoopControlsView->systemNameLabel->setText(title);

      // Cooling Type

      m_hvacAirLoopControlsView->coolingTypeLabel->setText(tr("Unclassified Cooling Type"));

      std::vector<model::ModelObject> modelObjects = t_airLoopHVAC->supplyComponents(model::CoilCoolingDXSingleSpeed::iddObjectType());
      if (!modelObjects.empty()) {
        m_hvacAirLoopControlsView->coolingTypeLabel->setText(tr("DX Cooling"));
      }

      modelObjects = t_airLoopHVAC->supplyComponents(model::CoilCoolingDXTwoSpeed::iddObjectType());
      if (!modelObjects.empty()) {
        m_hvacAirLoopControlsView->coolingTypeLabel->setText(tr("DX Cooling"));
      }

      modelObjects = t_airLoopHVAC->supplyComponents(model::CoilCoolingWater::iddObjectType());
      if (!modelObjects.empty()) {
        m_hvacAirLoopControlsView->coolingTypeLabel->setText(tr("Chilled Water"));
      }

      modelObjects = t_airLoopHVAC->supplyComponents(model::AirLoopHVACUnitaryHeatPumpAirToAir::iddObjectType());
      if (!modelObjects.empty()) {
        m_hvacAirLoopControlsView->coolingTypeLabel->setText(tr("DX Cooling"));
      }

      // Heating Type

      m_hvacAirLoopControlsView->heatingTypeLabel->setText(tr("Unclassified Heating Type"));

      modelObjects = t_airLoopHVAC->supplyComponents(model::CoilHeatingGas::iddObjectType());
      if (!modelObjects.empty()) {
        m_hvacAirLoopControlsView->heatingTypeLabel->setText(tr("Gas Heating"));
      }

      modelObjects = t_airLoopHVAC->supplyComponents(model::CoilHeatingElectric::iddObjectType());
      if (!modelObjects.empty()) {
        m_hvacAirLoopControlsView->heatingTypeLabel->setText(tr("Electric Heating"));
      }

      modelObjects = t_airLoopHVAC->supplyComponents(model::CoilHeatingWater::iddObjectType());
      if (!modelObjects.empty()) {
        m_hvacAirLoopControlsView->heatingTypeLabel->setText(tr("Hot Water"));
      }

      modelObjects = t_airLoopHVAC->supplyComponents(model::AirLoopHVACUnitaryHeatPumpAirToAir::iddObjectType());
      if (!modelObjects.empty()) {
        m_hvacAirLoopControlsView->heatingTypeLabel->setText(tr("Air Source Heat Pump"));
      }

      // HVAC Operation Schedule

      auto* systemAvailabilityVectorController = new SystemAvailabilityVectorController();
      systemAvailabilityVectorController->attach(t_airLoopHVAC.get());
      m_systemAvailabilityDropZone = new OSDropZone(systemAvailabilityVectorController);
      m_systemAvailabilityDropZone->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
      m_systemAvailabilityDropZone->setMinItems(1);
      m_systemAvailabilityDropZone->setMaxItems(1);
      m_systemAvailabilityDropZone->setItemsRemoveable(false);
      m_systemAvailabilityDropZone->setAcceptDrops(true);
      m_systemAvailabilityDropZone->setItemsAcceptDrops(true);
      m_systemAvailabilityDropZone->setEnabled(true);
      m_hvacAirLoopControlsView->hvacOperationViewSwitcher->setView(m_systemAvailabilityDropZone);

      // Allow clicking on the Schedule to see it in the right column inspector
      connect(m_systemAvailabilityDropZone.data(), &OSDropZone::itemClicked, systemAvailabilityVectorController,
              &SystemAvailabilityVectorController::onDropZoneItemClicked);

      // Night Cycle Control

      m_hvacAirLoopControlsView->nightCycleComboBox->setEnabled(true);

      std::string nightCycleControlType = t_airLoopHVAC->nightCycleControlType();

      int nightCycleSelectorIndex = m_hvacAirLoopControlsView->nightCycleComboBox->findData(QString::fromStdString(nightCycleControlType));

      m_hvacAirLoopControlsView->nightCycleComboBox->setCurrentIndex(nightCycleSelectorIndex);

      connect(m_hvacAirLoopControlsView->nightCycleComboBox, static_cast<void (QComboBox::*)(int)>(&QComboBox::currentIndexChanged), this,
              &HVACControlsController::onNightCycleComboBoxIndexChanged);

      // Mechanical Ventilation

      if (boost::optional<model::AirLoopHVACOutdoorAirSystem> oaSystem = t_airLoopHVAC->airLoopHVACOutdoorAirSystem()) {
        model::ControllerOutdoorAir controllerOutdoorAir = oaSystem->getControllerOutdoorAir();

        model::ControllerMechanicalVentilation controllerMechanicalVentilation = controllerOutdoorAir.controllerMechanicalVentilation();

        m_mechanicalVentilationView = new MechanicalVentilationView();

        m_hvacAirLoopControlsView->ventilationViewSwitcher->setView(m_mechanicalVentilationView);

        // Economizer Control Type

        connect(m_mechanicalVentilationView->economizerComboBox, static_cast<void (QComboBox::*)(int)>(&QComboBox::currentIndexChanged), this,
                &HVACControlsController::onEconomizerComboBoxIndexChanged);

        std::string economizerControlType = controllerOutdoorAir.getEconomizerControlType();

        int economizerIndex = m_mechanicalVentilationView->economizerComboBox->findData(QString::fromStdString(economizerControlType));

        m_mechanicalVentilationView->economizerComboBox->setCurrentIndex(economizerIndex);

        // Ventilation Calculation Method

        connect(m_mechanicalVentilationView->ventilationCalcMethodComboBox, static_cast<void (QComboBox::*)(int)>(&QComboBox::currentIndexChanged),
                this, &HVACControlsController::onVentilationCalcMethodComboBoxIndexChanged);

        std::string ventilationMethod = controllerMechanicalVentilation.systemOutdoorAirMethod();

        int ventilationMethodIndex = m_mechanicalVentilationView->ventilationCalcMethodComboBox->findData(QString::fromStdString(ventilationMethod));

        m_mechanicalVentilationView->ventilationCalcMethodComboBox->setCurrentIndex(ventilationMethodIndex);

        // Demand Controlled Ventilation

        // m_mechanicalVentilationView->dcvButton->bind(controllerMechanicalVentilation,"demandControlledVentilation");
        m_mechanicalVentilationView->dcvButton->bind(
          controllerMechanicalVentilation,
          std::bind(&model::ControllerMechanicalVentilation::demandControlledVentilation, controllerMechanicalVentilation),
          boost::optional<BoolSetter>(std::bind(&model::ControllerMechanicalVentilation::setDemandControlledVentilationNoFail,
                                                controllerMechanicalVentilation, std::placeholders::_1)),
          boost::optional<NoFailAction>(
            std::bind(&model::ControllerMechanicalVentilation::resetDemandControlledVentilation, controllerMechanicalVentilation)),
          boost::optional<BasicQuery>(
            std::bind(&model::ControllerMechanicalVentilation::isDemandControlledVentilationDefaulted, controllerMechanicalVentilation)));
      } else {
        m_noMechanicalVentilationView = new NoMechanicalVentilationView();

        m_hvacAirLoopControlsView->ventilationViewSwitcher->setView(m_noMechanicalVentilationView);
      }

      // Supply Air Temperature
      boost::optional<model::SetpointManager> spm_;
      for (auto& spm : t_airLoopHVAC->supplyOutletNode().setpointManagers()) {
        if (istringEqual("Temperature", spm.controlVariable())) {
          spm_ = spm;
          break;
        }
      }

      if (spm_) {
        if (auto spmSZR_ = spm_->optionalCast<model::SetpointManagerSingleZoneReheat>()) {
          m_singleZoneSPMView = new SingleZoneSPMView("SingleZoneReheat");

          m_hvacAirLoopControlsView->supplyAirTemperatureViewSwitcher->setView(m_singleZoneSPMView);

          for (auto& thermalZone : t_airLoopHVAC->thermalZones()) {
            m_singleZoneSPMView->controlZoneComboBox->addItem(QString::fromStdString(thermalZone.nameString()), toQString(thermalZone.handle()));
          }

          m_singleZoneSPMView->controlZoneComboBox->addItem("", toQString(UUID()));

          if (boost::optional<model::ThermalZone> tz = spmSZR_->controlZone()) {
            int index = m_singleZoneSPMView->controlZoneComboBox->findData(toQString(tz->handle()));

            if (index > -1) {
              m_singleZoneSPMView->controlZoneComboBox->setCurrentIndex(index);
            } else {
              m_singleZoneSPMView->controlZoneComboBox->addItem(QString::fromStdString(tz->nameString()), toQString(tz->handle()));

              int i = m_singleZoneSPMView->controlZoneComboBox->count() - 1;

              m_singleZoneSPMView->controlZoneComboBox->setCurrentIndex(i);
            }
          } else {
            int index = m_singleZoneSPMView->controlZoneComboBox->findData(toQString(UUID()));

            OS_ASSERT(index > -1);

            m_singleZoneSPMView->controlZoneComboBox->setCurrentIndex(index);
          }

          connect(m_singleZoneSPMView->controlZoneComboBox, static_cast<void (QComboBox::*)(int)>(&QComboBox::currentIndexChanged), this,
                  &HVACControlsController::onControlZoneComboBoxChangedSingleZoneReheat);
        } else if (auto spmSZR_ = spm_->optionalCast<model::SetpointManagerSingleZoneHeating>()) {
          m_singleZoneSPMView = new SingleZoneSPMView("SingleZoneHeating");

          m_hvacAirLoopControlsView->supplyAirTemperatureViewSwitcher->setView(m_singleZoneSPMView);

          for (auto& thermalZone : t_airLoopHVAC->thermalZones()) {
            m_singleZoneSPMView->controlZoneComboBox->addItem(QString::fromStdString(thermalZone.nameString()), toQString(thermalZone.handle()));
          }

          m_singleZoneSPMView->controlZoneComboBox->addItem("", toQString(UUID()));

          if (boost::optional<model::ThermalZone> tz = spmSZR_->controlZone()) {
            int index = m_singleZoneSPMView->controlZoneComboBox->findData(toQString(tz->handle()));

            if (index > -1) {
              m_singleZoneSPMView->controlZoneComboBox->setCurrentIndex(index);
            } else {
              m_singleZoneSPMView->controlZoneComboBox->addItem(QString::fromStdString(tz->nameString()), toQString(tz->handle()));

              int i = m_singleZoneSPMView->controlZoneComboBox->count() - 1;

              m_singleZoneSPMView->controlZoneComboBox->setCurrentIndex(i);
            }
          } else {
            int index = m_singleZoneSPMView->controlZoneComboBox->findData(toQString(UUID()));

            OS_ASSERT(index > -1);

            m_singleZoneSPMView->controlZoneComboBox->setCurrentIndex(index);
          }

          connect(m_singleZoneSPMView->controlZoneComboBox, static_cast<void (QComboBox::*)(int)>(&QComboBox::currentIndexChanged), this,
                  &HVACControlsController::onControlZoneComboBoxChangedSingleZoneHeating);
        } else if (auto spmSZR_ = spm_->optionalCast<model::SetpointManagerSingleZoneCooling>()) {
          m_singleZoneSPMView = new SingleZoneSPMView("SingleZoneCooling");

          m_hvacAirLoopControlsView->supplyAirTemperatureViewSwitcher->setView(m_singleZoneSPMView);

          for (auto& thermalZone : t_airLoopHVAC->thermalZones()) {
            m_singleZoneSPMView->controlZoneComboBox->addItem(QString::fromStdString(thermalZone.nameString()), toQString(thermalZone.handle()));
          }

          m_singleZoneSPMView->controlZoneComboBox->addItem("", toQString(UUID()));

          if (boost::optional<model::ThermalZone> tz = spmSZR_->controlZone()) {
            int index = m_singleZoneSPMView->controlZoneComboBox->findData(toQString(tz->handle()));

            if (index > -1) {
              m_singleZoneSPMView->controlZoneComboBox->setCurrentIndex(index);
            } else {
              m_singleZoneSPMView->controlZoneComboBox->addItem(QString::fromStdString(tz->nameString()), toQString(tz->handle()));

              int i = m_singleZoneSPMView->controlZoneComboBox->count() - 1;

              m_singleZoneSPMView->controlZoneComboBox->setCurrentIndex(i);
            }
          } else {
            int index = m_singleZoneSPMView->controlZoneComboBox->findData(toQString(UUID()));

            OS_ASSERT(index > -1);

            m_singleZoneSPMView->controlZoneComboBox->setCurrentIndex(index);
          }

          connect(m_singleZoneSPMView->controlZoneComboBox, static_cast<void (QComboBox::*)(int)>(&QComboBox::currentIndexChanged), this,
                  &HVACControlsController::onControlZoneComboBoxChangedSingleZoneCooling);
        } else if (auto spmS_ = spm_->optionalCast<model::SetpointManagerScheduled>()) {
          m_scheduledSPMView = new ScheduledSPMView();

          m_hvacAirLoopControlsView->supplyAirTemperatureViewSwitcher->setView(m_scheduledSPMView);

          auto* supplyAirTempScheduleVectorController = new SupplyAirTempScheduleVectorController();
          supplyAirTempScheduleVectorController->attach(spmS_.get());
          m_supplyAirTempScheduleDropZone = new OSDropZone(supplyAirTempScheduleVectorController);
          m_supplyAirTempScheduleDropZone->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
          m_supplyAirTempScheduleDropZone->setMinItems(1);
          m_supplyAirTempScheduleDropZone->setMaxItems(1);
          m_supplyAirTempScheduleDropZone->setItemsRemoveable(false);
          m_supplyAirTempScheduleDropZone->setAcceptDrops(true);
          m_supplyAirTempScheduleDropZone->setItemsAcceptDrops(true);
          m_supplyAirTempScheduleDropZone->setEnabled(true);
          m_scheduledSPMView->supplyAirTemperatureViewSwitcher->setView(m_supplyAirTempScheduleDropZone);

          // Allow clicking on the Schedule to see it in the right column inspector
          connect(m_supplyAirTempScheduleDropZone.data(), &OSDropZone::itemClicked, supplyAirTempScheduleVectorController,
                  &SupplyAirTempScheduleVectorController::onDropZoneItemClicked);
        } else if (auto spmFOAT_ = spm_->optionalCast<model::SetpointManagerFollowOutdoorAirTemperature>()) {
          m_followOATempSPMView = new FollowOATempSPMView(*spmFOAT_);

          m_hvacAirLoopControlsView->supplyAirTemperatureViewSwitcher->setView(m_followOATempSPMView);
        } else if (auto spmOAR_ = spm_->optionalCast<model::SetpointManagerOutdoorAirReset>()) {
          m_oaResetSPMView = new OAResetSPMView(*spmOAR_);

          m_hvacAirLoopControlsView->supplyAirTemperatureViewSwitcher->setView(m_oaResetSPMView);
        } else if (auto spmWarmest_ = spm_->optionalCast<model::SetpointManagerWarmest>()) {
          m_warmestColdestSPMView = new WarmestColdestSPMView(*spmWarmest_);

          m_hvacAirLoopControlsView->supplyAirTemperatureViewSwitcher->setView(m_warmestColdestSPMView);
        } else if (auto spmWarmestTempFlow_ = spm_->optionalCast<model::SetpointManagerWarmestTemperatureFlow>()) {
          m_warmestColdestSPMView = new WarmestColdestSPMView(*spmWarmestTempFlow_);

          m_hvacAirLoopControlsView->supplyAirTemperatureViewSwitcher->setView(m_warmestColdestSPMView);
        } else if (auto spmColdest_ = spm_->optionalCast<model::SetpointManagerColdest>()) {
          m_warmestColdestSPMView = new WarmestColdestSPMView(*spmColdest_);

          m_hvacAirLoopControlsView->supplyAirTemperatureViewSwitcher->setView(m_warmestColdestSPMView);
        } else {
          // Unsupported SPM, but there is one
          m_noSupplyAirTempControlView = new NoSupplyAirTempControlView(*spm_);

          m_hvacAirLoopControlsView->supplyAirTemperatureViewSwitcher->setView(m_noSupplyAirTempControlView);
        }
      } else {

        if (!t_airLoopHVAC->supplyComponents(model::AirLoopHVACUnitaryHeatPumpAirToAir::iddObjectType()).empty()) {
          auto hp = t_airLoopHVAC->supplyComponents(model::AirLoopHVACUnitaryHeatPumpAirToAir::iddObjectType())
                      .back()
                      .cast<model::AirLoopHVACUnitaryHeatPumpAirToAir>();

          m_airLoopHVACUnitaryHeatPumpAirToAirControlView = new AirLoopHVACUnitaryHeatPumpAirToAirControlView();

          m_hvacAirLoopControlsView->supplyAirTemperatureViewSwitcher->setView(m_airLoopHVACUnitaryHeatPumpAirToAirControlView);

          std::vector<model::ThermalZone> thermalZones = t_airLoopHVAC->thermalZones();

          for (auto& thermalZone : thermalZones) {
            m_airLoopHVACUnitaryHeatPumpAirToAirControlView->controlZoneComboBox->addItem(QString::fromStdString(thermalZone.nameString()),
                                                                                          toQString(thermalZone.handle()));
          }

          m_airLoopHVACUnitaryHeatPumpAirToAirControlView->controlZoneComboBox->addItem("", toQString(UUID()));

          if (boost::optional<model::ThermalZone> tz = hp.controllingZone()) {
            int index = m_airLoopHVACUnitaryHeatPumpAirToAirControlView->controlZoneComboBox->findData(toQString(tz->handle()));

            if (index > -1) {
              m_airLoopHVACUnitaryHeatPumpAirToAirControlView->controlZoneComboBox->setCurrentIndex(index);
            } else {
              m_airLoopHVACUnitaryHeatPumpAirToAirControlView->controlZoneComboBox->addItem(QString::fromStdString(tz->nameString()),
                                                                                            toQString(tz->handle()));

              int i = m_airLoopHVACUnitaryHeatPumpAirToAirControlView->controlZoneComboBox->count() - 1;

              m_airLoopHVACUnitaryHeatPumpAirToAirControlView->controlZoneComboBox->setCurrentIndex(i);
            }
          } else {
            int index = m_airLoopHVACUnitaryHeatPumpAirToAirControlView->controlZoneComboBox->findData(toQString(UUID()));

            OS_ASSERT(index > -1);

            m_airLoopHVACUnitaryHeatPumpAirToAirControlView->controlZoneComboBox->setCurrentIndex(index);
          }

          connect(m_airLoopHVACUnitaryHeatPumpAirToAirControlView->controlZoneComboBox,
                  static_cast<void (QComboBox::*)(int)>(&QComboBox::currentIndexChanged), this,
                  &HVACControlsController::onUnitaryHeatPumpControlZoneChanged);
        } else {
          m_noSupplyAirTempControlView = new NoSupplyAirTempControlView();

          m_hvacAirLoopControlsView->supplyAirTemperatureViewSwitcher->setView(m_noSupplyAirTempControlView);
        }
      }

      // AVM List
      auto* availabilityManagerObjectVectorController = new AvailabilityManagerObjectVectorController();
      availabilityManagerObjectVectorController->attach(t_airLoopHVAC.get());
      m_availabilityManagerDropZone = new OSDropZone(availabilityManagerObjectVectorController, tr("Drag From Library"), QSize(0, 0), false);
      m_availabilityManagerDropZone->setFixedSize(QSize(OSItem::ITEM_WIDTH + 20, 10 * 50));
      m_availabilityManagerDropZone->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
      m_availabilityManagerDropZone->setMinItems(0);
      m_availabilityManagerDropZone->setMaxItems(10);
      m_availabilityManagerDropZone->setItemsRemoveable(true);
      m_availabilityManagerDropZone->setAcceptDrops(true);
      m_availabilityManagerDropZone->setItemsAcceptDrops(true);
      m_availabilityManagerDropZone->setEnabled(true);
      m_availabilityManagerDropZone->setItemsDraggable(true);
      m_hvacAirLoopControlsView->availabilityManagerViewSwitcher->setView(m_availabilityManagerDropZone);

      // When clicking on the drop zone item, pull it on the MainRightColumnController
      connect(m_availabilityManagerDropZone.data(), &OSDropZone::itemClicked, availabilityManagerObjectVectorController,
              &AvailabilityManagerObjectVectorController::onDropZoneItemClicked);

      m_hvacAirLoopControlsView->setUpdatesEnabled(true);

    }

    // Else if a plantLoop
    else if (boost::optional<model::PlantLoop> t_plantLoop = plantLoop()) {

      m_hvacPlantLoopControlsView->setUpdatesEnabled(false);

      delete m_systemAvailabilityDropZone;

      QString title;
      title.append(QString::fromStdString(t_plantLoop->nameString()));
      m_hvacPlantLoopControlsView->systemNameLabel->setText(title);

      const openstudio::ComponentType plType = t_plantLoop->componentType();

      if (plType == openstudio::ComponentType::Both) {
        m_hvacPlantLoopControlsView->plantLoopTypeLabel->setText(tr("Both"));
        m_hvacPlantLoopControlsView->plantLoopTypeLabel->setStyleSheet("QLabel { color : orange; }");
      } else if (plType == openstudio::ComponentType::Heating) {
        m_hvacPlantLoopControlsView->plantLoopTypeLabel->setText(tr("Heating"));
        m_hvacPlantLoopControlsView->plantLoopTypeLabel->setStyleSheet("QLabel { color : red; }");
      } else if (plType == openstudio::ComponentType::Cooling) {
        m_hvacPlantLoopControlsView->plantLoopTypeLabel->setText(tr("Cooling"));
        m_hvacPlantLoopControlsView->plantLoopTypeLabel->setStyleSheet("QLabel { color : blue; }");
      } else if (plType == openstudio::ComponentType::None) {
        m_hvacPlantLoopControlsView->plantLoopTypeLabel->setText(tr("None"));
        m_hvacPlantLoopControlsView->plantLoopTypeLabel->setStyleSheet("QLabel { color : black; }");
      }

      // Heating Components
      QString heatingComps("<ul>");
      // std::vector<model::HVACComponent> heatingComponents = openstudio::energyplus::heatingComponents(t_plantLoop.get());
      for (const model::HVACComponent& hc : openstudio::energyplus::heatingComponents(t_plantLoop.get())) {
        heatingComps.append("<li>");
        heatingComps.append(QString::fromStdString(hc.nameString()));
        heatingComps.append("</li>");
      }
      heatingComps.append("</ul>");
      m_hvacPlantLoopControlsView->heatingComponentsLabel->setText(heatingComps);

      // Cooling Components
      QString coolingComps("<ul>");
      // std::vector<model::HVACComponent> coolingComponents = openstudio::energyplus::coolingComponents(t_plantLoop.get());
      for (const model::HVACComponent& hc : openstudio::energyplus::coolingComponents(t_plantLoop.get())) {
        coolingComps.append("<li>");
        coolingComps.append(QString::fromStdString(hc.nameString()));
        coolingComps.append("</li>");
      }
      coolingComps.append("</ul>");
      m_hvacPlantLoopControlsView->coolingComponentsLabel->setText(coolingComps);

      // Setpoint Components
      QString setpointComps("<ul>");
      // std::vector<model::HVACComponent> setpointComponents = openstudio::energyplus::setpointComponents(t_plantLoop.get());
      for (const model::HVACComponent& hc : openstudio::energyplus::setpointComponents(t_plantLoop.get())) {
        setpointComps.append("<li>");
        setpointComps.append(QString::fromStdString(hc.nameString()));
        setpointComps.append("</li>");
      }
      setpointComps.append("</ul>");
      m_hvacPlantLoopControlsView->setpointComponentsLabel->setText(setpointComps);

      // Uncontrolled Components
      QString uncontrolledComps("<ul>");
      // std::vector<model::HVACComponent> uncontrolledComponents = openstudio::energyplus::uncontrolledComponents(t_plantLoop.get());
      for (const model::HVACComponent& hc : openstudio::energyplus::uncontrolledComponents(t_plantLoop.get())) {
        uncontrolledComps.append("<li>");
        uncontrolledComps.append(QString::fromStdString(hc.nameString()));
        uncontrolledComps.append("</li>");
      }
      uncontrolledComps.append("</ul>");
      m_hvacPlantLoopControlsView->uncontrolledComponentsLabel->setText(uncontrolledComps);

      // Supply Water Temperature
      boost::optional<model::SetpointManager> spm_;
      for (auto& spm : t_plantLoop->supplyOutletNode().setpointManagers()) {
        if (istringEqual("Temperature", spm.controlVariable())) {
          spm_ = spm;
          break;
        }
      }

      if (spm_) {
        if (auto spmS_ = spm_->optionalCast<model::SetpointManagerScheduled>()) {
          m_scheduledSPMView = new ScheduledSPMView();

          m_hvacPlantLoopControlsView->supplyTemperatureViewSwitcher->setView(m_scheduledSPMView);

          // It's name SupplyAir but whatever
          auto* supplyAirTempScheduleVectorController = new SupplyAirTempScheduleVectorController();
          supplyAirTempScheduleVectorController->attach(spmS_.get());
          m_supplyAirTempScheduleDropZone = new OSDropZone(supplyAirTempScheduleVectorController);
          m_supplyAirTempScheduleDropZone->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
          m_supplyAirTempScheduleDropZone->setMinItems(1);
          m_supplyAirTempScheduleDropZone->setMaxItems(1);
          m_supplyAirTempScheduleDropZone->setItemsRemoveable(false);
          m_supplyAirTempScheduleDropZone->setAcceptDrops(true);
          m_supplyAirTempScheduleDropZone->setItemsAcceptDrops(true);
          m_supplyAirTempScheduleDropZone->setEnabled(true);
          m_scheduledSPMView->supplyAirTemperatureViewSwitcher->setView(m_supplyAirTempScheduleDropZone);

          // Allow clicking on the Schedule to see it in the right column inspector
          connect(m_supplyAirTempScheduleDropZone.data(), &OSDropZone::itemClicked, supplyAirTempScheduleVectorController,
                  &SupplyAirTempScheduleVectorController::onDropZoneItemClicked);
        } else if (auto spmFOAT_ = spm_->optionalCast<model::SetpointManagerFollowOutdoorAirTemperature>()) {
          m_followOATempSPMView = new FollowOATempSPMView(*spmFOAT_);

          m_hvacPlantLoopControlsView->supplyTemperatureViewSwitcher->setView(m_followOATempSPMView);
        } else if (auto spmOAR_ = spm_->optionalCast<model::SetpointManagerOutdoorAirReset>()) {
          m_oaResetSPMView = new OAResetSPMView(*spmOAR_);

          m_hvacPlantLoopControlsView->supplyTemperatureViewSwitcher->setView(m_oaResetSPMView);
        } else if (auto spmFGT_ = spm_->optionalCast<model::SetpointManagerFollowGroundTemperature>()) {
          m_followGroundTempSPMView = new FollowGroundTempSPMView(*spmFGT_);

          m_hvacPlantLoopControlsView->supplyTemperatureViewSwitcher->setView(m_followGroundTempSPMView);
        } else if (auto spmFGT_ = spm_->optionalCast<model::SetpointManagerSystemNodeResetTemperature>()) {
          m_systemNodeResetSPMView = new SystemNodeResetSPMView(*spmFGT_);

          m_hvacPlantLoopControlsView->supplyTemperatureViewSwitcher->setView(m_systemNodeResetSPMView);

        } else {
          // Unsupported SPM, but there is one
          m_noSupplyAirTempControlView = new NoSupplyAirTempControlView(*spm_);

          m_hvacPlantLoopControlsView->supplyTemperatureViewSwitcher->setView(m_noSupplyAirTempControlView);
        }
      } else {
        // No SPM
        m_noSupplyAirTempControlView = new NoSupplyAirTempControlView();

        m_hvacPlantLoopControlsView->supplyTemperatureViewSwitcher->setView(m_noSupplyAirTempControlView);
      }

      // AvailabilityManagers

      auto* availabilityManagerObjectVectorController = new AvailabilityManagerObjectVectorController();
      availabilityManagerObjectVectorController->attach(t_plantLoop.get());
      // m_availabilityManagerDropZone = new OSDropZone(availabilityManagerObjectVectorController);
      m_availabilityManagerDropZone = new OSDropZone(availabilityManagerObjectVectorController, tr("Drag From Library"), QSize(0, 0), false);

      m_availabilityManagerDropZone->setFixedSize(QSize(OSItem::ITEM_WIDTH + 20, 10 * 50));
      m_availabilityManagerDropZone->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
      m_availabilityManagerDropZone->setMinItems(0);
      m_availabilityManagerDropZone->setMaxItems(10);
      m_availabilityManagerDropZone->setItemsRemoveable(true);
      m_availabilityManagerDropZone->setAcceptDrops(true);
      m_availabilityManagerDropZone->setItemsAcceptDrops(true);
      m_availabilityManagerDropZone->setEnabled(true);
      m_availabilityManagerDropZone->setItemsDraggable(true);
      m_hvacPlantLoopControlsView->availabilityManagerViewSwitcher->setView(m_availabilityManagerDropZone);

      // When clicking on the drop zone item, pull it on the MainRightColumnController
      connect(m_availabilityManagerDropZone.data(), &OSDropZone::itemClicked, availabilityManagerObjectVectorController,
              &AvailabilityManagerObjectVectorController::onDropZoneItemClicked);

      m_hvacPlantLoopControlsView->setUpdatesEnabled(true);
    }

    m_dirty = false;
  }
}

void HVACControlsController::onEconomizerComboBoxIndexChanged(int index) {
  boost::optional<model::AirLoopHVAC> t_airLoopHVAC = airLoopHVAC();

  OS_ASSERT(t_airLoopHVAC);

  boost::optional<model::AirLoopHVACOutdoorAirSystem> oaSystem = t_airLoopHVAC->airLoopHVACOutdoorAirSystem();

  OS_ASSERT(oaSystem);

  model::ControllerOutdoorAir controllerOutdoorAir = oaSystem->getControllerOutdoorAir();

  OS_ASSERT(m_mechanicalVentilationView);

  QString data = m_mechanicalVentilationView->economizerComboBox->itemData(index).toString();

  controllerOutdoorAir.setEconomizerControlType(data.toStdString());
}

void HVACControlsController::onVentilationCalcMethodComboBoxIndexChanged(int index) {
  boost::optional<model::AirLoopHVAC> t_airLoopHVAC = airLoopHVAC();

  OS_ASSERT(t_airLoopHVAC);

  boost::optional<model::AirLoopHVACOutdoorAirSystem> oaSystem = t_airLoopHVAC->airLoopHVACOutdoorAirSystem();

  OS_ASSERT(oaSystem);

  model::ControllerOutdoorAir controllerOutdoorAir = oaSystem->getControllerOutdoorAir();

  model::ControllerMechanicalVentilation controllerMechanicalVentilation = controllerOutdoorAir.controllerMechanicalVentilation();

  OS_ASSERT(m_mechanicalVentilationView);

  QString data = m_mechanicalVentilationView->ventilationCalcMethodComboBox->itemData(index).toString();

  controllerMechanicalVentilation.setSystemOutdoorAirMethod(data.toStdString());
}

void HVACControlsController::onNightCycleComboBoxIndexChanged(int index) {
  boost::optional<model::AirLoopHVAC> t_airLoopHVAC = airLoopHVAC();

  OS_ASSERT(t_airLoopHVAC);

  QString data = m_hvacAirLoopControlsView->nightCycleComboBox->itemData(index).toString();

  t_airLoopHVAC->setNightCycleControlType(data.toStdString());
}

void HVACControlsController::onControlZoneComboBoxChangedSingleZoneReheat(int index) {
  QString stringHandle = m_singleZoneSPMView->controlZoneComboBox->itemData(index).toString();

  UUID handle(toUUID(stringHandle));

  model::Model t_model = m_hvacSystemsController->model();

  boost::optional<model::ThermalZone> tz = t_model.getModelObject<model::ThermalZone>(handle);

  boost::optional<model::AirLoopHVAC> t_airLoopHVAC = airLoopHVAC();

  OS_ASSERT(t_airLoopHVAC);

  std::vector<model::SetpointManagerSingleZoneReheat> setpointManagers =
    subsetCastVector<model::SetpointManagerSingleZoneReheat>(t_airLoopHVAC->supplyOutletNode().setpointManagers());
  if (!setpointManagers.empty()) {
    model::SetpointManagerSingleZoneReheat spm = setpointManagers.front();
    if (tz) {
      spm.setControlZone(*tz);
    } else {
      spm.resetControlZone();
    }
  }
}

void HVACControlsController::onControlZoneComboBoxChangedSingleZoneHeating(int index) {
  QString stringHandle = m_singleZoneSPMView->controlZoneComboBox->itemData(index).toString();

  UUID handle(toUUID(stringHandle));

  model::Model t_model = m_hvacSystemsController->model();

  boost::optional<model::ThermalZone> tz = t_model.getModelObject<model::ThermalZone>(handle);

  boost::optional<model::AirLoopHVAC> t_airLoopHVAC = airLoopHVAC();

  OS_ASSERT(t_airLoopHVAC);

  std::vector<model::SetpointManagerSingleZoneHeating> setpointManagers =
    subsetCastVector<model::SetpointManagerSingleZoneHeating>(t_airLoopHVAC->supplyOutletNode().setpointManagers());
  if (!setpointManagers.empty()) {
    model::SetpointManagerSingleZoneHeating spm = setpointManagers.front();
    if (tz) {
      spm.setControlZone(*tz);
    } else {
      spm.resetControlZone();
    }
  }
}

void HVACControlsController::onControlZoneComboBoxChangedSingleZoneCooling(int index) {
  QString stringHandle = m_singleZoneSPMView->controlZoneComboBox->itemData(index).toString();

  UUID handle(toUUID(stringHandle));

  model::Model t_model = m_hvacSystemsController->model();

  boost::optional<model::ThermalZone> tz = t_model.getModelObject<model::ThermalZone>(handle);

  boost::optional<model::AirLoopHVAC> t_airLoopHVAC = airLoopHVAC();

  OS_ASSERT(t_airLoopHVAC);

  std::vector<model::SetpointManagerSingleZoneCooling> setpointManagers =
    subsetCastVector<model::SetpointManagerSingleZoneCooling>(t_airLoopHVAC->supplyOutletNode().setpointManagers());
  if (!setpointManagers.empty()) {
    model::SetpointManagerSingleZoneCooling spm = setpointManagers.front();
    if (tz) {
      spm.setControlZone(*tz);
    } else {
      spm.resetControlZone();
    }
  }
}

void HVACControlsController::onUnitaryHeatPumpControlZoneChanged(int index) {
  QString stringHandle = m_airLoopHVACUnitaryHeatPumpAirToAirControlView->controlZoneComboBox->itemData(index).toString();

  UUID handle(toUUID(stringHandle));

  model::Model t_model = m_hvacSystemsController->model();

  boost::optional<model::ThermalZone> tz = t_model.getModelObject<model::ThermalZone>(handle);

  boost::optional<model::AirLoopHVAC> t_airLoopHVAC = airLoopHVAC();

  OS_ASSERT(t_airLoopHVAC);

  std::vector<model::ModelObject> modelObjects = t_airLoopHVAC->supplyComponents(model::AirLoopHVACUnitaryHeatPumpAirToAir::iddObjectType());

  OS_ASSERT(!modelObjects.empty());

  auto hp = modelObjects.back().cast<model::AirLoopHVACUnitaryHeatPumpAirToAir>();

  if (tz) {
    hp.setControllingZone(tz.get());
  } else {
    hp.resetControllingZone();
  }
}

void HVACControlsController::updateLater() {
  m_dirty = true;

  QTimer::singleShot(0, this, &HVACControlsController::update);
}

HVACLayoutController::HVACLayoutController(HVACSystemsController* hvacSystemsController)
  : m_hvacGraphicsView(new HVACGraphicsView()),
    m_hvacSystemsController(hvacSystemsController)
// m_refrigerationController(std::make_shared<RefrigerationController>())
{
  connect(m_hvacSystemsController->hvacSystemsView()->hvacToolbarView->zoomOutButton, &QPushButton::clicked, m_hvacGraphicsView.data(),
          &HVACGraphicsView::zoomOut);

  connect(m_hvacSystemsController->hvacSystemsView()->hvacToolbarView->zoomInButton, &QPushButton::clicked, m_hvacGraphicsView.data(),
          &HVACGraphicsView::zoomIn);

  updateLater();
}

HVACLayoutController::~HVACLayoutController() {
  delete m_hvacGraphicsView;
}

//std::shared_ptr<RefrigerationController> HVACLayoutController::refrigerationController() const
//{
//  return m_refrigerationController;
//}

HVACGraphicsView* HVACLayoutController::hvacGraphicsView() const {
  return m_hvacGraphicsView;
}

void HVACLayoutController::goToServiceWaterScene() {
  // A null UUID signals the service water scene

  m_hvacSystemsController->setCurrentHandle(toQString(UUID()));
}

void HVACLayoutController::clearSceneSelection() {
  if (QGraphicsScene* scene = m_hvacGraphicsView->scene()) {
    scene->clearSelection();
  }
}

void HVACLayoutController::update() {
  if (m_dirty) {
    model::Model t_model = m_hvacSystemsController->model();

    // Remove old stuff
    if (QGraphicsScene* oldScene = m_hvacGraphicsView->scene()) {
      oldScene->deleteLater();
    }

    QString handle = m_hvacSystemsController->currentHandle();

    boost::optional<model::ModelObject> mo = t_model.getModelObject<model::ModelObject>(toUUID(handle));

    if (mo) {
      if (boost::optional<model::AirLoopHVACDedicatedOutdoorAirSystem> doas = mo->optionalCast<model::AirLoopHVACDedicatedOutdoorAirSystem>()) {
        m_hvacSystemsController->hvacSystemsView()->hvacToolbarView->showControls(true);

        auto* doasScene = new DOASScene(doas.get());

        m_hvacGraphicsView->setScene(doasScene);

        connect(doasScene, &DOASScene::modelObjectSelected, this, &HVACLayoutController::onModelObjectSelected);

        connect(doasScene, &DOASScene::removeModelObjectClicked, this, &HVACLayoutController::removeModelObject);

        // Clicking a served air loop goes to it
        connect(doasScene, &DOASScene::innerNodeClicked, this, &HVACLayoutController::goToOtherLoop);

        connect(doasScene, static_cast<void (DOASScene::*)(OSItemId, model::HVACComponent&)>(&DOASScene::hvacComponentDropped), this,
                &HVACLayoutController::addLibraryObjectToModelNode);
      } else if (boost::optional<model::Loop> loop = mo->optionalCast<model::Loop>()) {
        m_hvacSystemsController->hvacSystemsView()->hvacToolbarView->showControls(true);

        auto* loopScene = new LoopScene(loop.get());

        m_hvacGraphicsView->setScene(loopScene);

        connect(loopScene, &LoopScene::modelObjectSelected, this, &HVACLayoutController::onModelObjectSelected);

        connect(loopScene, &LoopScene::removeModelObjectClicked, this, &HVACLayoutController::removeModelObject);

        connect(loopScene, &LoopScene::innerNodeClicked, this, &HVACLayoutController::goToOtherLoop);

        connect(loopScene, static_cast<void (LoopScene::*)(OSItemId, model::HVACComponent&)>(&LoopScene::hvacComponentDropped), this,
                &HVACLayoutController::addLibraryObjectToModelNode);
      } else if (boost::optional<model::WaterUseConnections> waterUseConnections = mo->optionalCast<model::WaterUseConnections>()) {
        m_hvacSystemsController->hvacSystemsView()->hvacToolbarView->showControls(false);

        m_hvacSystemsController->hvacSystemsView()->hvacToolbarView->label->setText(QString::fromStdString(waterUseConnections->nameString()));

        auto* waterUseConnectionsScene = new WaterUseConnectionsDetailScene(waterUseConnections.get());

        m_hvacGraphicsView->setScene(waterUseConnectionsScene);

        connect(waterUseConnectionsScene,
                static_cast<void (WaterUseConnectionsDetailScene::*)(OSItemId, model::HVACComponent&)>(
                  &WaterUseConnectionsDetailScene::hvacComponentDropped),
                this, &HVACLayoutController::addLibraryObjectToModelNode);

        connect(waterUseConnectionsScene, &WaterUseConnectionsDetailScene::modelObjectSelected, this, &HVACLayoutController::onModelObjectSelected);

        connect(waterUseConnectionsScene, &WaterUseConnectionsDetailScene::goToServiceWaterSceneClicked, this,
                &HVACLayoutController::goToServiceWaterScene);

        connect(waterUseConnectionsScene, &WaterUseConnectionsDetailScene::innerNodeClicked, this, &HVACLayoutController::goToOtherLoop);

        connect(waterUseConnectionsScene, &WaterUseConnectionsDetailScene::removeModelObjectClicked, this, &HVACLayoutController::removeModelObject);
      }
    }
    //else if(handle == REFRIGERATION)
    //{
    //  //RefrigerationScene * refrigerationScene = new RefrigerationScene();

    //  //m_hvacGraphicsView->setScene(m_refrigerationController->refrigerationScene().data());
    //}
    else {
      m_hvacSystemsController->hvacSystemsView()->hvacToolbarView->showControls(true);

      auto* serviceWaterScene = new ServiceWaterScene(t_model);

      m_hvacGraphicsView->setScene(serviceWaterScene);

      connect(serviceWaterScene, static_cast<void (ServiceWaterScene::*)(OSItemId)>(&ServiceWaterScene::hvacComponentDropped), this,
              &HVACLayoutController::addLibraryObjectToTopLevel);

      connect(serviceWaterScene, &ServiceWaterScene::modelObjectSelected, this, &HVACLayoutController::onModelObjectSelected);

      connect(serviceWaterScene, &ServiceWaterScene::removeModelObjectClicked, this, &HVACLayoutController::removeModelObject);
    }
  }

  m_dirty = false;
}

void HVACLayoutController::updateLater() {
  m_dirty = true;

  QTimer::singleShot(0, this, &HVACLayoutController::update);
}

SystemAvailabilityVectorController::SystemAvailabilityVectorController() : ModelObjectVectorController() {}

SystemAvailabilityVectorController::~SystemAvailabilityVectorController() {}

void SystemAvailabilityVectorController::attach(const model::ModelObject& modelObject) {
  detach();

  m_modelObject = modelObject;

  if (m_modelObject) {
    m_model = m_modelObject->model();

    m_model->getImpl<model::detail::Model_Impl>()->onChange.connect<OSVectorController, &OSVectorController::reportItems>(this);
  }

  reportItems();
}

void SystemAvailabilityVectorController::detach() {
  if (m_modelObject) {
    m_modelObject.reset();
  }

  if (m_model) {
    m_model->getImpl<model::detail::Model_Impl>()->onChange.disconnect<OSVectorController, &OSVectorController::reportItems>(this);

    m_model.reset();
  }

  reportItems();
}

boost::optional<model::AirLoopHVAC> SystemAvailabilityVectorController::airLoopHVAC() {
  if (m_modelObject && !m_modelObject->handle().isNull()) {
    return m_modelObject->optionalCast<model::AirLoopHVAC>();
  } else {
    return boost::none;
  }
}

std::vector<OSItemId> SystemAvailabilityVectorController::makeVector() {
  std::vector<OSItemId> result;

  if (boost::optional<model::AirLoopHVAC> _airLoopHVAC = airLoopHVAC()) {
    result.push_back(modelObjectToItemId(_airLoopHVAC->availabilitySchedule(), false));
  }

  return result;
}

void SystemAvailabilityVectorController::onDrop(const OSItemId& itemId) {
  if (boost::optional<model::AirLoopHVAC> _airLoopHVAC = airLoopHVAC()) {
    boost::optional<model::ModelObject> mo = this->getModelObject(itemId);

    if (mo) {
      if (mo->optionalCast<model::Schedule>()) {
        if (this->fromComponentLibrary(itemId)) {
          mo = mo->clone(_airLoopHVAC->model());
        }

        auto schedule = mo->cast<model::Schedule>();
        _airLoopHVAC->setAvailabilitySchedule(schedule);
      }
    }
  }
}

void SystemAvailabilityVectorController::onReplaceItem(OSItem* /*currentItem*/, const OSItemId& replacementItemId) {
  onDrop(replacementItemId);
}

SupplyAirTempScheduleVectorController::SupplyAirTempScheduleVectorController() : ModelObjectVectorController() {}

SupplyAirTempScheduleVectorController::~SupplyAirTempScheduleVectorController() {}

void SystemAvailabilityVectorController::onDropZoneItemClicked(OSItem* item) {
  OSAppBase::instance()->currentDocument()->mainRightColumnController()->inspectModelObjectByItem(item, false);
}

void SupplyAirTempScheduleVectorController::attach(const model::ModelObject& modelObject) {
  detach();

  m_modelObject = modelObject;

  if (m_modelObject) {
    m_model = m_modelObject->model();

    m_model->getImpl<model::detail::Model_Impl>()->onChange.connect<OSVectorController, &OSVectorController::reportItems>(this);
  }

  reportItems();
}

void SupplyAirTempScheduleVectorController::detach() {
  if (m_modelObject) {
    m_modelObject.reset();
  }

  if (m_model) {
    m_model->getImpl<model::detail::Model_Impl>()->onChange.disconnect<OSVectorController, &OSVectorController::reportItems>(this);

    m_model.reset();
  }
}

boost::optional<model::SetpointManagerScheduled> SupplyAirTempScheduleVectorController::setpointManagerScheduled() {
  if (m_modelObject && !m_modelObject->handle().isNull()) {
    return m_modelObject->optionalCast<model::SetpointManagerScheduled>();
  } else {
    return boost::none;
  }
}

std::vector<OSItemId> SupplyAirTempScheduleVectorController::makeVector() {
  std::vector<OSItemId> result;

  if (boost::optional<model::SetpointManagerScheduled> t_setpointManagerScheduled = setpointManagerScheduled()) {
    if (boost::optional<model::Schedule> schedule = t_setpointManagerScheduled->schedule()) {
      result.push_back(modelObjectToItemId(schedule.get(), false));
    }
  }

  return result;
}

void SupplyAirTempScheduleVectorController::onDrop(const OSItemId& itemId) {
  if (boost::optional<model::SetpointManagerScheduled> t_setpointManagerScheduled = setpointManagerScheduled()) {
    boost::optional<model::ModelObject> mo = getModelObject(itemId);

    if (mo) {
      if (mo->optionalCast<model::Schedule>()) {
        if (this->fromComponentLibrary(itemId)) {
          mo = mo->clone(t_setpointManagerScheduled->model());
        }

        auto schedule = mo->cast<model::Schedule>();
        t_setpointManagerScheduled->setSchedule(schedule);
      }
    }
  }
}

void SupplyAirTempScheduleVectorController::onReplaceItem(OSItem* /*currentItem*/, const OSItemId& replacementItemId) {
  onDrop(replacementItemId);
}

void SupplyAirTempScheduleVectorController::onDropZoneItemClicked(OSItem* item) {
  OSAppBase::instance()->currentDocument()->mainRightColumnController()->inspectModelObjectByItem(item, false);
}

/***********************************************************************************************************************
 *        A V A I L A B I L I T Y    M A N A G E R S - AvailabilityManagerObjectVectorController
 ***********************************************************************************************************************/

// CLASSIC ONES

// CTOR
AvailabilityManagerObjectVectorController::AvailabilityManagerObjectVectorController() : ModelObjectVectorController() {}

AvailabilityManagerObjectVectorController::~AvailabilityManagerObjectVectorController() {}

void AvailabilityManagerObjectVectorController::attach(const model::ModelObject& modelObject) {
  detach();

  m_modelObject = modelObject;

  if (m_modelObject) {
    m_model = m_modelObject->model();

    m_model->getImpl<model::detail::Model_Impl>()->onChange.connect<OSVectorController, &OSVectorController::reportItems>(this);
  }

  reportItems();
}

void AvailabilityManagerObjectVectorController::detach() {
  if (m_modelObject) {
    m_modelObject.reset();
  }

  if (m_model) {
    m_model->getImpl<model::detail::Model_Impl>()->onChange.disconnect<OSVectorController, &OSVectorController::reportItems>(this);

    m_model.reset();
  }

  reportItems();
}

// ACTUAL STUFF

boost::optional<model::PlantLoop> AvailabilityManagerObjectVectorController::currentLoop() {
  if (m_modelObject && !m_modelObject->handle().isNull()) {
    return m_modelObject->optionalCast<model::PlantLoop>();
  } else {
    return boost::none;
  }
}

boost::optional<model::AvailabilityManagerAssignmentList> AvailabilityManagerObjectVectorController::avmList() {
  if (m_modelObject && !m_modelObject->handle().isNull()) {
    if (auto mo = m_modelObject->optionalCast<model::Loop>()) {
      model::Loop loop = mo.get();
      return loop.getImpl<model::detail::Loop_Impl>()->availabilityManagerAssignmentList();
    }
    /*
     *if (auto mo = m_modelObject->optionalCast<model::PlantLoop>())
     *{
     *  model::PlantLoop p =  m_modelObject->cast<model::PlantLoop>();
     *  return p.getImpl<model::detail::PlantLoop_Impl>()->availabilityManagerAssignmentList();
     *}
     *else if (auto mo = m_modelObject->optionalCast<model::AirLoopHVAC>())
     *{
     *  model::AirLoopHVAC a =  m_modelObject->cast<model::AirLoopHVAC>();
     *  return a.getImpl<model::detail::AirLoopHVAC_Impl>()->availabilityManagerAssignmentList();
     *}
     */
  }

  return boost::none;
}

void AvailabilityManagerObjectVectorController::onChangeRelationship(const model::ModelObject& /*modelObject*/, int /*index*/, Handle /*newHandle*/,
                                                                     Handle /*oldHandle*/) {
  emit itemIds(makeVector());
}

void AvailabilityManagerObjectVectorController::onDataChange(const model::ModelObject& /*modelObject*/) {
  emit itemIds(makeVector());
}

std::vector<OSItemId> AvailabilityManagerObjectVectorController::makeVector() {
  std::vector<OSItemId> result;

  /*
   *if( boost::optional<model::PlantLoop> t_currentLoop = currentLoop() )
   *{
   *  for( const auto& avm: t_currentLoop->availabilityManagers() ) {
   *    result.push_back(modelObjectToItemId(avm, false));
   *  }
   *}
   */
  if (boost::optional<model::AvailabilityManagerAssignmentList> t_avmList = avmList()) {
    for (const auto& avm : t_avmList->availabilityManagers()) {
      result.push_back(modelObjectToItemId(avm, false));
    }
  }

  return result;
}

void AvailabilityManagerObjectVectorController::onRemoveItem(OSItem* item) {

  /**
  if( boost::optional<model::Loop> t_currentLoop = currentLoop() )

    model::LayeredConstruction construction = m_modelObject->cast<model::LayeredConstruction>();
    std::vector<model::Material> layers = construction.layers();
    OSAppBase * app = OSAppBase::instance();
    unsigned idx = 0;
    for (model::Material layer : layers){
      boost::optional<model::ModelObject> modelObject = app->currentDocument()->getModelObject(item->itemId());
      if(modelObject){
        if(modelObject->handle() == layer.handle()){
          construction.eraseLayer(idx);
          break;
        }
        idx++;
      }
    }
  }*/

  /*
   *if( boost::optional<model::PlantLoop> t_currentLoop = currentLoop() )
   *{
   *  // Start by getting the old one
   *  ModelObjectItem* modelObjectItem = qobject_cast<ModelObjectItem*>(item);
   *  OS_ASSERT(modelObjectItem);
   *  model::ModelObject modelObject = modelObjectItem->modelObject();
   *  if (!modelObject.handle().isNull()) {
   *    // There is no reason we shouldn't enter this code block if the onDrop is fine...
   *    if (modelObject.optionalCast<model::AvailabilityManager>()) {
   *      model::AvailabilityManager c_avm = modelObject.cast<model::AvailabilityManager>();
   *      t_currentLoop->removeAvailabilityManager(c_avm);
   *    }
   *  }
   *}
   */

  if (boost::optional<model::AvailabilityManagerAssignmentList> t_avmList = avmList()) {
    // We get the avm
    auto* modelObjectItem = qobject_cast<ModelObjectItem*>(item);
    OS_ASSERT(modelObjectItem);
    model::ModelObject modelObject = modelObjectItem->modelObject();
    if (!modelObject.handle().isNull()) {
      // There is no reason we shouldn't enter this code block if the onDrop is fine...
      if (auto avm_ = modelObject.optionalCast<model::AvailabilityManager>()) {
        // And we remove it
        t_avmList->removeAvailabilityManager(avm_.get());
      }
    }
  }
}

void AvailabilityManagerObjectVectorController::onReplaceItem(OSItem* currentItem, const OSItemId& replacementItemId) {
  // Start by making sure the replacement object is indeed an AvailabilityManager
  if (boost::optional<model::AvailabilityManagerAssignmentList> t_avmList = avmList()) {
    boost::optional<model::ModelObject> mo = getModelObject(replacementItemId);
    if (mo) {
      if (mo->optionalCast<model::AvailabilityManager>()) {
        // If we drag from the library onto an existing, we want clone, then add at the priority of the one existing
        // It will shift all other AVMs forward, and the user will be able to delete the one he dragged onto if he wants
        bool fromLibrary = false;
        if (this->fromComponentLibrary(replacementItemId)) {
          fromLibrary = true;
          mo = mo->clone(t_avmList->model());
        }

        auto new_avm = mo->cast<model::AvailabilityManager>();

        // Now that we know it's an AVM, start by getting the one being dragged ONTO
        auto* modelObjectItem = qobject_cast<ModelObjectItem*>(currentItem);
        OS_ASSERT(modelObjectItem);
        model::ModelObject modelObject = modelObjectItem->modelObject();
        if (!modelObject.handle().isNull()) {
          // There is no reason we shouldn't enter this code block if the onDrop is fine...
          if (auto avm_ = modelObject.optionalCast<model::AvailabilityManager>()) {

            // Get the priority of the current avm
            unsigned priority = t_avmList->availabilityManagerPriority(avm_.get());

            if (fromLibrary) {
              // Insert the new avm at this priority
              t_avmList->addAvailabilityManager(new_avm, priority);
            } else {
              // We are dragging an existing AVM onto another existing one
              // We shift them instead, by setting the priority of the one being dragged to the one being dragger onto
              t_avmList->setAvailabilityManagerPriority(new_avm, priority);
            }
          }
        }
      }
    }
  }
}

/* On Drop, if it's an AvailabilityManager, call currentLoop->addAvailabilityManager */
void AvailabilityManagerObjectVectorController::onDrop(const OSItemId& itemId) {
  if (boost::optional<model::AvailabilityManagerAssignmentList> t_avmList = avmList()) {
    boost::optional<model::ModelObject> mo = getModelObject(itemId);

    if (mo) {
      if (mo->optionalCast<model::AvailabilityManager>()) {
        if (this->fromComponentLibrary(itemId)) {
          mo = mo->clone(t_avmList->model());
        }

        auto avm = mo->cast<model::AvailabilityManager>();
        t_avmList->addAvailabilityManager(avm);
      }
    }
  }
}

void AvailabilityManagerObjectVectorController::onDropZoneItemClicked(OSItem* item) {

  OSAppBase::instance()->currentDocument()->mainRightColumnController()->inspectModelObjectByItem(item, false);

  /*
 *  if( boost::optional<model::AvailabilityManagerAssignmentList> t_avmList = avmList() )
 *  {
 *    // We get the avm
 *    ModelObjectItem* modelObjectItem = qobject_cast<ModelObjectItem*>(item);
 *    OS_ASSERT(modelObjectItem);
 *    model::ModelObject modelObject = modelObjectItem->modelObject();
 *    if (!modelObject.handle().isNull()) {
 *      // There is no reason we shouldn't enter this code block if the onDrop is fine...
 *      if (modelObject.optionalCast<model::AvailabilityManager>()) {
 *        model::AvailabilityManager c_avm = modelObject.cast<model::AvailabilityManager>();
 *
 *        OSAppBase::instance()->currentDocument()->mainRightColumnController()->inspectModelObject(mo,false);
 *
 *        // inspectModelObjectByItem(OSItem * item, bool readOnly)
 *      }
 *    }
 *  }
 */
}

}  // namespace openstudio
