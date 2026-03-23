#pragma once

#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QTextEdit>
#include "core/ProjectIndexer.h"

class Application;

class ProjectView : public QWidget
{
    Q_OBJECT
public:
    explicit ProjectView(Application* app, QWidget *parent = nullptr);
    void SetProject(const Project& project);

private slots:
    void SaveChanges();

private:
    void SetupUI();
    void ApplyStyles();

private:
    Application* m_app;
    Project m_currentProject;

    QLabel* m_nameLabel;
    QLabel* m_subLabel;
    
    QLineEdit* m_tagsEdit;
    QLineEdit* m_hoursEdit;
    QTextEdit* m_notesArea;
};
