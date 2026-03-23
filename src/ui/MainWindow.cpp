#include "MainWindow.h"
#include "app/Application.h"
#include "Sidebar.h"
#include "Dashboard.h"
#include "ProjectView.h"
#include "SettingsView.h"
#include "core/ProjectIndexer.h"
#include <QHBoxLayout>
#include <QVBoxLayout>

MainWindow::MainWindow(Application* app, QWidget *parent)
    : QMainWindow(parent), m_app(app)
{
    SetupUI();
    ApplyStyles();
}

MainWindow::~MainWindow()
{
}

void MainWindow::SetupUI()
{
    setMinimumSize(1000, 640);
    setWindowTitle("LivePilot");

    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QHBoxLayout* mainLayout = new QHBoxLayout(centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // Sidebar
    m_sidebar = new Sidebar(this);
    mainLayout->addWidget(m_sidebar);

    // Content area
    m_contentStack = new QStackedWidget(this);
    mainLayout->addWidget(m_contentStack, 1);

    m_dashboard = new Dashboard(m_app, this);
    m_projectView = new ProjectView(m_app, this);
    m_settingsView = new SettingsView(m_app, this);

    m_contentStack->addWidget(m_dashboard);
    m_contentStack->addWidget(m_projectView);
    m_contentStack->addWidget(m_settingsView);

    connect(m_sidebar, &Sidebar::navButtonClicked, this, &MainWindow::SwitchView);
    connect(m_dashboard, &Dashboard::projectSelected, this, &MainWindow::OpenProject);
}

void MainWindow::ApplyStyles()
{
    setStyleSheet(R"(
        QMainWindow {
            background-color: #f5f5f5;
        }
        QStackedWidget {
            background-color: #f5f5f5;
        }
    )");
}

void MainWindow::SwitchView(int index)
{
    m_contentStack->setCurrentIndex(index);
}

void MainWindow::OpenProject(const Project& project)
{
    m_projectView->SetProject(project);
    m_contentStack->setCurrentIndex(1); // ProjectView
}
