#include "TrayManager.h"
#include "Application.h"
#include "ui/MainWindow.h"
#include <QSystemTrayIcon>
#include <QMenu>
#include <QAction>
#include <QStyle>

TrayManager::TrayManager(Application* app)
    : m_app(app), m_trayIcon(nullptr)
{
}

TrayManager::~TrayManager()
{
    Shutdown();
}

bool TrayManager::Init()
{
    if (!m_app || !m_app->GetMainWindow()) return false;

    m_trayIcon = new QSystemTrayIcon(m_app->GetMainWindow());
    
    // Use standard style icon as default
    // Safety check for style object
    if (m_app->GetMainWindow()->style()) {
        m_trayIcon->setIcon(m_app->GetMainWindow()->style()->standardIcon(QStyle::SP_ComputerIcon));
    }

    QMenu* menu = new QMenu(m_app->GetMainWindow());
    
    QAction* openAction = menu->addAction("Open LivePilot");
    QObject::connect(openAction, &QAction::triggered, [this]() {
        if (m_app) m_app->ToggleWindow();
    });

    menu->addSeparator();

    QAction* exitAction = menu->addAction("Exit");
    QObject::connect(exitAction, &QAction::triggered, [this]() {
        if (m_app) m_app->Exit();
    });

    m_trayIcon->setContextMenu(menu);
    m_trayIcon->setToolTip("LivePilot");

    QObject::connect(m_trayIcon, &QSystemTrayIcon::activated, [this](QSystemTrayIcon::ActivationReason reason) {
        if (reason == QSystemTrayIcon::Trigger || reason == QSystemTrayIcon::DoubleClick) {
            if (m_app) m_app->ToggleWindow();
        }
    });

    m_trayIcon->show();
    return true;
}

void TrayManager::Shutdown()
{
    if (m_trayIcon) {
        m_trayIcon->hide();
        delete m_trayIcon;
        m_trayIcon = nullptr;
    }
}
