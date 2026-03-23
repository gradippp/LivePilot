#include <QApplication>
#include <QStyleFactory>
#include "app/Application.h"
#include "ui/MainWindow.h"
#include <windows.h>
#include <iostream>

int main(int argc, char *argv[])
{
    // WORKAROUND: Disable desktop settings awareness to avoid qstylehints nullptr crash
    // This is often needed on specific Windows environments with certain Qt 6 builds.
    QApplication::setDesktopSettingsAware(false);

    QApplication qtApp(argc, argv);
    
    // Force a stable, built-in style
    QApplication::setStyle(QStyleFactory::create("Fusion"));
    
    qtApp.setApplicationName("LivePilot");
    qtApp.setQuitOnLastWindowClosed(false);

    Application app;
    if (!app.Init(&qtApp))
    {
        return 1;
    }

    if (app.GetMainWindow()) {
        app.GetMainWindow()->show();
    }

    return qtApp.exec();
}
