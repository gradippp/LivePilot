#pragma once

#include <QWidget>
#include <QLineEdit>
#include <QScrollArea>
#include <QGridLayout>
#include <vector>

class Application;
struct Project;

class ProjectCard : public QWidget
{
    Q_OBJECT
public:
    explicit ProjectCard(const Project& project, QWidget* parent = nullptr);
signals:
    void clicked(const Project& project);
protected:
    void mousePressEvent(QMouseEvent* event) override;
    void enterEvent(QEnterEvent* event) override;
    void leaveEvent(QEvent* event) override;
private:
    const Project& m_project;
};

class Dashboard : public QWidget
{
    Q_OBJECT
public:
    explicit Dashboard(Application* app, QWidget *parent = nullptr);
signals:
    void projectSelected(const Project& project);
public slots:
    void Refresh();
private:
    void SetupUI();
    void ApplyStyles();
private:
    Application* m_app;
    QLineEdit* m_searchEdit;
    QScrollArea* m_scrollArea;
    QWidget* m_gridWidget;
    QGridLayout* m_gridLayout;
};
