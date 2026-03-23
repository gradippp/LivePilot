#pragma once

#include <QMainWindow>
#include <QStackedWidget>
#include <memory>

class Application;
class Sidebar;
class Dashboard;
class ProjectView;
class SettingsView;
struct Project;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(Application* app, QWidget *parent = nullptr);
    ~MainWindow();

    void SwitchView(int index);
    void OpenProject(const Project& project);

private:
    void SetupUI();
    void ApplyStyles();

private:
    Application* m_app;
    
    Sidebar* m_sidebar;
    QStackedWidget* m_contentStack;
    
    Dashboard* m_dashboard;
    ProjectView* m_projectView;
    SettingsView* m_settingsView;
};
