#pragma once

#include <QWidget>
#include <QVBoxLayout>
#include <QLineEdit>

class Application;

class SettingsView : public QWidget
{
    Q_OBJECT
public:
    explicit SettingsView(Application* app, QWidget *parent = nullptr);

private:
    void SetupUI();
    void ApplyStyles();
    void RefreshPaths();

private:
    Application* m_app;
    QVBoxLayout* m_pathsContainer;
    QLineEdit* m_pathEdit;
};
