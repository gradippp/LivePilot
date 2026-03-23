#pragma once

#include <memory>
#include <vector>
#include <string>
#include "core/ConfigManager.h"
#include "core/ProjectIndexer.h"
#include "core/MetadataEngine.h"

class MainWindow;
class TrayManager;
class QApplication;

class Application
{
public:
    Application();
    ~Application();

    bool Init(QApplication* qtApp);
    void Shutdown();

    void ToggleWindow();
    void Exit();

    MetadataEngine* GetMetadataEngine() const { return m_metadataEngine.get(); }
    ProjectIndexer* GetProjectIndexer() const { return m_projectIndexer.get(); }
    ConfigManager* GetConfigManager() const { return m_configManager.get(); }
    MainWindow* GetMainWindow() const { return m_mainWindow.get(); }

private:
    QApplication* m_qtApp;
    std::unique_ptr<MainWindow> m_mainWindow;
    std::unique_ptr<TrayManager> m_trayManager;
    std::unique_ptr<ConfigManager> m_configManager;
    std::unique_ptr<MetadataEngine> m_metadataEngine;
    std::unique_ptr<ProjectIndexer> m_projectIndexer;
};
