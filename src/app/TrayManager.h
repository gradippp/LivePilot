#pragma once

#include <memory>
#include <QSystemTrayIcon>

class Application;

class TrayManager
{
public:
    TrayManager(Application* app);
    ~TrayManager();

    bool Init();
    void Shutdown();

private:
    Application* m_app;
    QSystemTrayIcon* m_trayIcon;
};
