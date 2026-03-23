#include "Application.h"
#include "ui/MainWindow.h"
#include "app/TrayManager.h"
#include <QApplication>
#include <iostream>

Application::Application()
    : m_qtApp(nullptr)
{
}

Application::~Application()
{
    Shutdown();
}

bool Application::Init(QApplication* qtApp)
{
    m_qtApp = qtApp;

    m_configManager = std::make_unique<ConfigManager>();
    if (!m_configManager->Load()) {
        m_configManager->Save();
    }

    m_metadataEngine = std::make_unique<MetadataEngine>();
    if (!m_metadataEngine->Load()) {
        m_metadataEngine->Save();
    }

    m_projectIndexer = std::make_unique<ProjectIndexer>(*m_configManager, *m_metadataEngine);
    m_projectIndexer->Scan();

    m_mainWindow = std::make_unique<MainWindow>(this);
    // show will be handled by ToggleWindow or early show in main

    m_trayManager = std::make_unique<TrayManager>(this);
    if (!m_trayManager->Init()) {
        return false;
    }

    return true;
}

void Application::Shutdown()
{
    m_trayManager.reset();
    m_mainWindow.reset();
    m_projectIndexer.reset();
    m_metadataEngine.reset();
    m_configManager.reset();
}

void Application::ToggleWindow()
{
    if (m_mainWindow) {
        if (m_mainWindow->isVisible()) {
            m_mainWindow->hide();
        } else {
            m_mainWindow->show();
            m_mainWindow->raise();
            m_mainWindow->activateWindow();
        }
    }
}

void Application::Exit()
{
    if (m_qtApp) m_qtApp->quit();
}
