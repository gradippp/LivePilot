#include "Sidebar.h"
#include <QLabel>
#include <QSpacerItem>

Sidebar::Sidebar(QWidget *parent)
    : QWidget(parent)
{
    SetupUI();
    ApplyStyles();
}

void Sidebar::SetupUI()
{
    setFixedWidth(72);

    m_layout = new QVBoxLayout(this);
    m_layout->setContentsMargins(0, 32, 0, 32);
    m_layout->setSpacing(32);

    // Top: Logo
    QLabel* logo = new QLabel("LP", this);
    logo->setAlignment(Qt::AlignCenter);
    logo->setStyleSheet("font-weight: bold; font-size: 24px; color: #111111;");
    m_layout->addWidget(logo);

    // Middle Navigation
    QWidget* navContainer = new QWidget(this);
    QVBoxLayout* navLayout = new QVBoxLayout(navContainer);
    navLayout->setContentsMargins(0, 0, 0, 0);
    navLayout->setSpacing(16);

    m_buttonGroup = new QButtonGroup(this);
    m_buttonGroup->setExclusive(true);

    auto createNavBtn = [&](const QString& iconText, int index, bool checked = false) {
        QPushButton* btn = new QPushButton(iconText, this);
        btn->setCheckable(true);
        btn->setChecked(checked);
        btn->setFixedSize(48, 48);
        m_buttonGroup->addButton(btn, index);
        navLayout->addWidget(btn, 0, Qt::AlignCenter);
        return btn;
    };

    // Note: Using text characters as icon placeholders for now
    createNavBtn("H", 0, true); // Home -> Dashboard
    createNavBtn("S", 1);       // Search placeholder (currently same as home or future view)

    m_layout->addWidget(navContainer);

    m_layout->addStretch();

    // Bottom: Settings
    QPushButton* settingsBtn = new QPushButton("C", this);
    settingsBtn->setCheckable(true);
    settingsBtn->setFixedSize(48, 48);
    m_buttonGroup->addButton(settingsBtn, 2);
    m_layout->addWidget(settingsBtn, 0, Qt::AlignCenter);

    connect(m_buttonGroup, &QButtonGroup::idClicked, this, &Sidebar::navButtonClicked);
}

void Sidebar::ApplyStyles()
{
    setStyleSheet(R"(
        Sidebar {
            background-color: #ffffff;
            border-right: 1px solid #eeeeee;
        }
        QPushButton {
            border: none;
            background-color: transparent;
            font-weight: bold;
            font-size: 18px;
            color: #666666;
            border-radius: 8px;
        }
        QPushButton:hover {
            background-color: #f5f5f5;
        }
        QPushButton:checked {
            color: #111111;
            background-color: #f0f0f0;
        }
    )");
}
