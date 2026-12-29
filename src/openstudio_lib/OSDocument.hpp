/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) OpenStudio Coalition and other contributors.
*  See also https://openstudiocoalition.org/about/software_license/
***********************************************************************************************************************/

#ifndef OPENSTUDIO_OSDOCUMENT_HPP
#define OPENSTUDIO_OSDOCUMENT_HPP

#include "../shared_gui_components/OSQObjectController.hpp"
#include "../shared_gui_components/BaseDocument.hpp"
#include "../openstudio_qt_utils/QMetaTypes.hpp"

#include <openstudio/model/Model.hpp>
#include <openstudio/model/ModelObject.hpp>

#include <QObject>
#include <QString>

#include <boost/smart_ptr.hpp>

class QDir;

namespace openstudio {

namespace runmanager {
class RunManager;
}
class MainTabController;

class MainRightColumnController;

class InspectorController;

class MainWindow;

class LibraryTabWidget;

class OSItemId;

class BuildingComponentDialog;

class ApplyMeasureNowDialog;

class Workspace;

/**
 * OSDocument manages the full lifecycle of an OpenStudio model within the application: loading
 * from disk, saving, reverting, and closing. It owns all the domain tab controllers and their
 * views, constructs the complete tab bar layout, and coordinates undo/redo, units (IP/SI), and
 * weather file management.
 */
class OSDocument
  : public OSQObjectController
  , public BaseDocument
{
  Q_OBJECT

 public:
  OSDocument(const openstudio::model::Model& library, const openstudio::path& resourcesPath, openstudio::model::OptionalModel model = boost::none,
             QString filePath = QString(), bool isPlugin = false, int startTabIndex = 0, int startSubTabIndex = 0);

  virtual ~OSDocument();

  // -------------------------------------------------------------------------
  // BaseDocument interface — pure virtual overrides
  // -------------------------------------------------------------------------

  // Returns the model associated with this document.
  model::Model model() override;
  // Returns true if the document has unsaved changes.
  bool modified() const override;
  // Returns the string path to the location where the document is saved.
  // If the document is unsaved an empty string will be returned.
  QString savePath() const override;
  // Returns the path to the directory where model resources are stored.
  QString modelTempDir() const override;
  // Returns the component library associated with this document.
  model::Model componentLibrary() const override;
  // Returns true if OSItemId's source is the model.
  bool fromModel(const OSItemId& itemId) const override;
  // Returns true if OSItemId's source is the componentLibrary.
  bool fromComponentLibrary(const OSItemId& itemId) const override;
  // Returns true if OSItemId's source is the BCL.
  bool fromBCL(const OSItemId& itemId) const override;
  std::vector<BCLComponent> componentAttributeSearch(const std::vector<std::pair<std::string, std::string>>& pairs) const override;
  // Returns IddObjectType from either model, componentLibrary, or BCL.
  boost::optional<IddObjectType> getIddObjectType(const OSItemId& itemId) const override;
  // Returns the model object from either model or componentLibrary if possible.
  // Does not return model object from BCL.
  boost::optional<model::ModelObject> getModelObject(const OSItemId& itemId) const override;
  // Returns the component from BCL identified by itemId.
  boost::optional<model::Component> getComponent(const OSItemId& itemId) const override;

  // -------------------------------------------------------------------------
  // OSDocument-specific API
  // -------------------------------------------------------------------------

  // TODO: create a BaseMainWindow interface in shared_gui_components and change this
  // to a virtual method `BaseMainWindow* mainWindow()` in BaseDocument.
  // This will allow us to split up openstudio_lib into domain-specific libraries
  // (e.g. constructions_gui, hvac_gui, etc.) which need to call mainWindow().
  MainWindow* mainWindow();

  // Sets the model — closes all current windows.
  // Call app->setQuitOnLastWindowClosed(false) before calling this.
  void setModel(const model::Model& model, bool modified, bool saveCurrentTabs);

  // Sets the component library associated with this document.
  void setComponentLibrary(const openstudio::model::Model& model);

  // Returns false if the LocalBCL cannot be accessed.
  bool haveLocalBCL() const;

  boost::optional<BCLComponent> getLocalComponent(const std::string& uid, const std::string& versionId = "") const;
  boost::optional<BCLMeasure> getLocalMeasure(const std::string& uid, const std::string& versionId = "") const;
  std::vector<BCLComponent> getLocalComponents() const;
  std::vector<BCLMeasure> getLocalMeasures() const;

  // Removes all components with uid but NOT currentVersionId.
  size_t removeOutdatedLocalComponents(const std::string& uid, const std::string& currentVersionId) const;
  // Removes all measures with uid but NOT currentVersionId.
  size_t removeOutdatedLocalMeasures(const std::string& uid, const std::string& currentVersionId) const;

  // Returns the index of the current tab.
  int verticalTabIndex();

  // Returns the index of the current sub tab, or -1 if there are no sub tabs.
  int subTabIndex() const;

  enum VerticalTabID
  {
    SITE = 0,
    SCHEDULES,
    CONSTRUCTIONS,
    LOADS,
    SPACE_TYPES,
    GEOMETRY,
    FACILITY,
    SPACES,
    THERMAL_ZONES,
    HVAC_SYSTEMS,
    ELECTRIC_LOAD_CENTER,
    OUTPUT_VARIABLES,
    SIMULATION_SETTINGS,
    RUBY_SCRIPTS,
    RUN_SIMULATION,
    RESULTS_SUMMARY
  };

  enum HorizontalTabID
  {
    MY_MODEL,
    LIBRARY,
    EDIT
  };

  // TODO: promote to BaseDocument once MainRightColumnController is extracted into an
  // IMainRightColumnController interface with no openstudio_lib dependency.
  std::shared_ptr<MainRightColumnController> mainRightColumnController() const;

  // DLM: would like for this to not be a member variable since it is only used as a modal dialog with a well defined lifetime
  boost::shared_ptr<ApplyMeasureNowDialog> m_applyMeasureNowDialog;

 signals:

  void closeClicked();

  void importClicked();

  void importgbXMLClicked();

  void importSDDClicked();

  void importIFCClicked();

  void loadFileClicked();

  void osmDropped(QString path);

  void changeDefaultLibrariesClicked();

  void configureExternalToolsClicked();

  void changeLanguageClicked(const QString& rLanguage);

  void loadLibraryClicked();

  void loadExampleModelClicked();

  void loadShoeboxModelClicked();

  void newClicked();

  void exitClicked();

  void helpClicked();

  void checkForUpdateClicked();

  void debugWebglClicked();

  void aboutClicked();

  // called before actual save (copy from temp to user location) occurs
  void modelSaving(const openstudio::path& t_path);

  void downloadComponentsClicked();

  void openLibDlgClicked();

  void toolsUpdated();

  void toggleUnitsClicked(bool displayIP);

  void toggleDisplayAdditionalPropsClicked(bool displayAdditionalProps);

  void treeChanged(const openstudio::UUID& t_uuid);

  void enableRevertToSaved(bool enable);

 public slots:

  // BaseDocument interface — pure virtual overrides
  void markAsModified() override;
  void markAsUnmodified() override;
  void enable() override;
  void disable() override;
  void openSidebar() override;

  // OSDocument-specific slots
  void exportIdf();
  void exportgbXML();
  void exportSDD();

  // returns if a file was saved
  bool save();
  // returns if a file was saved
  bool saveAs();

  void showRunManagerPreferences();
  void scanForTools();
  void closeSidebar();
  void openBclDlg();
  void openMeasuresBclDlg();
  void openMeasuresDlg();
  void openChangeMeasuresDirDlg();

 private slots:

  void onVerticalTabSelected(int verticalId);

  void showStartTabAndStartSubTab();

  void initializeModel();

  void toggleUnits(bool displayIP);

  void openLibDlg();

  void on_closeBclDlg();

  void on_closeMeasuresBclDlg();

  void changeBclLogin();

  void updateWindowFilePath();

  void updateSubTabSelected(int id);

  void addStandardMeasures();

 public slots:

  void enableTabsAfterRun();
  void disableTabsDuringRun();
  void weatherFileReset();

 private:
  enum fileType
  {
    SDD,
    GBXML
  };

  void exportFile(fileType type);

  friend class OpenStudioApp;

  REGISTER_LOGGER("openstudio.OSDocument");

  // Sets the file path and updates the window title to match.
  // Used by save and saveAs.
  void setSavePath(const QString& savePath);

  // When opening an OSM, check the model for a weather file, if a weather file is listed
  // copy it into the temp directory.  If the listed weather file cannot be found, remove the
  // weather file object.  Returns false if the user's weather file is reset, returns true otherwise.
  bool fixWeatherFileInTemp(bool opening);

  void createTab(int verticalId);

  void createTabButtons();

  openstudio::model::Model m_model;

  openstudio::model::Model m_compLibrary;

  openstudio::path m_resourcesPath;

  MainWindow* m_mainWindow;

  BuildingComponentDialog* m_onlineMeasuresBclDialog;

  BuildingComponentDialog* m_onlineBclDialog;

  BuildingComponentDialog* m_localLibraryDialog;

  //std::shared_ptr<OSConsoleWidget> m_consoleWidget;

  std::shared_ptr<MainTabController> m_mainTabController;

  std::shared_ptr<MainRightColumnController> m_mainRightColumnController;

  QString m_savePath = QString();
  QString m_modelTempDir = QString();

  int m_mainTabId = 0;
  int m_subTabId = 0;
  bool m_isPlugin;
  mutable bool m_haveLocalBCL = true;

  int m_verticalId;
  std::vector<int> m_subTabIds;

  bool m_enableTabsAfterRun = true;

  bool m_tabButtonsCreated = false;
};

}  // namespace openstudio

#endif  // OPENSTUDIO_OSDOCUMENT_HPP
