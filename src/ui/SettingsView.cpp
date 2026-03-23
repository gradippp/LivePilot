#include "SettingsView.h"
#include "app/Application.h"
#include <QLabel>
#include <QPushButton>
#include <QCheckBox>
#include <QScrollArea>

SettingsView::SettingsView(Application* app, QWidget *parent)
    : QWidget(parent), m_app(app)
{
    SetupUI();
    ApplyStyles();
}

void SettingsView::SetupUI()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(32, 32, 32, 32);
    mainLayout->setAlignment(Qt::AlignHCenter);

    QWidget* container = new QWidget();
    container->setFixedWidth(600);
    QVBoxLayout* layout = new QVBoxLayout(container);
    layout->setSpacing(32);

    QLabel* title = new QLabel("Settings", this);
    title->setStyleSheet("font-weight: bold; font-size: 28px; color: #111111;");
    layout->addWidget(title);

    auto addSection = [&](const QString& name) {
        QVBoxLayout* secLayout = new QVBoxLayout();
        secLayout->setSpacing(16);
        QLabel* secTitle = new QLabel(name, this);
        secTitle->setStyleSheet("font-weight: bold; font-size: 18px; color: #111111;");
        secLayout->addWidget(secTitle);
        layout->addLayout(secLayout);
        return secLayout;
    };

    // General Section
    auto general = addSection("General");
    
    QHBoxLayout* themeLayout = new QHBoxLayout();
    themeLayout->addWidget(new QLabel("Theme:", this));
    QCheckBox* themeCheck = new QCheckBox("Light Mode", this);
    themeCheck->setChecked(true);
    themeLayout->addWidget(themeCheck);
    themeLayout->addStretch();
    general->addLayout(themeLayout);

    // Projects Section
    auto projects = addSection("Project Library");
    
    QHBoxLayout* addPathLayout = new QHBoxLayout();
    m_pathEdit = new QLineEdit(this);
    m_pathEdit->setPlaceholderText("%USERPROFILE%/Documents/Ableton Projects");
    m_pathEdit->setFixedHeight(40);
    
    QPushButton* addBtn = new QPushButton("Add Folder", this);
    addBtn->setFixedSize(120, 40);
    addBtn->setStyleSheet("background-color: #111111; color: white; border-radius: 8px; font-weight: bold;");
    
    addPathLayout->addWidget(m_pathEdit, 1);
    addPathLayout->addWidget(addBtn);
    projects->addLayout(addPathLayout);

    m_pathsContainer = new QVBoxLayout();
    m_pathsContainer->setSpacing(8);
    projects->addLayout(m_pathsContainer);

    // Discord Section
    auto discord = addSection("Discord Rich Presence");
    QCheckBox* discordCheck = new QCheckBox("Enable Rich Presence", this);
    discordCheck->setChecked(true);
    discord->addWidget(discordCheck);

    layout->addStretch();
    mainLayout->addWidget(container);

    connect(addBtn, &QPushButton::clicked, [this] {
        if (!m_pathEdit->text().isEmpty()) {
            m_app->GetConfigManager()->AddProjectPath(m_pathEdit->text().toStdString());
            m_app->GetProjectIndexer()->Scan();
            m_pathEdit->clear();
            RefreshPaths();
        }
    });

    RefreshPaths();
}

void SettingsView::ApplyStyles()
{
    setStyleSheet(R"(
        QLabel {
            font-size: 14px;
            color: #111111;
        }
        QLineEdit {
            background-color: #ffffff;
            border: 1px solid #eeeeee;
            border-radius: 8px;
            padding: 0 12px;
            color: #111111;
        }
        QCheckBox {
            spacing: 8px;
        }
        QCheckBox::indicator {
            width: 18px;
            height: 18px;
        }
    )");
}

void SettingsView::RefreshPaths()
{
    while (QLayoutItem* item = m_pathsContainer->takeAt(0)) {
        if (item->widget()) delete item->widget();
        delete item;
    }

    for (const auto& path : m_app->GetConfigManager()->GetProjectPaths()) {
        QWidget* row = new QWidget();
        QHBoxLayout* rowLayout = new QHBoxLayout(row);
        rowLayout->setContentsMargins(0, 0, 0, 0);

        QLabel* label = new QLabel(QString::fromStdString(path), this);
        label->setStyleSheet("color: #666666; font-size: 13px;");
        
        QPushButton* rmBtn = new QPushButton("Remove", this);
        rmBtn->setFixedSize(70, 24);
        rmBtn->setStyleSheet("color: #cc0000; border: none; font-size: 12px;");

        rowLayout->addWidget(label, 1);
        rowLayout->addWidget(rmBtn);
        m_pathsContainer->addWidget(row);

        connect(rmBtn, &QPushButton::clicked, [this, path] {
            auto paths = m_app->GetConfigManager()->GetProjectPaths();
            paths.erase(std::remove(paths.begin(), paths.end(), path), paths.end());
            m_app->GetConfigManager()->SetProjectPaths(paths);
            m_app->GetProjectIndexer()->Scan();
            RefreshPaths();
        });
    }
}
