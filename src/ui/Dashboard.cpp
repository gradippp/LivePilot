#include "Dashboard.h"
#include "app/Application.h"
#include "core/ProjectIndexer.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QMouseEvent>
#include <QEnterEvent>
#include <QGraphicsDropShadowEffect>

ProjectCard::ProjectCard(const Project& project, QWidget* parent)
    : QWidget(parent), m_project(project)
{
    setFixedSize(220, 140);
    setCursor(Qt::PointingHandCursor);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(16, 16, 16, 16);
    layout->setSpacing(8);

    QLabel* nameLabel = new QLabel(QString::fromStdString(project.name), this);
    nameLabel->setStyleSheet("font-weight: bold; font-size: 16px; color: #111111;");
    nameLabel->setWordWrap(true);
    layout->addWidget(nameLabel);

    QLabel* dateLabel = new QLabel(QString::fromStdString(project.lastModified), this);
    dateLabel->setStyleSheet("color: #666666; font-size: 12px;");
    layout->addWidget(dateLabel);

    layout->addStretch();

    if (!project.metadata.tags.empty()) {
        QWidget* tagsRow = new QWidget(this);
        QHBoxLayout* tagsLayout = new QHBoxLayout(tagsRow);
        tagsLayout->setContentsMargins(0, 0, 0, 0);
        tagsLayout->setSpacing(4);
        
        for (size_t i = 0; i < std::min(project.metadata.tags.size(), (size_t)2); ++i) {
            QLabel* tag = new QLabel(QString::fromStdString(project.metadata.tags[i]), this);
            tag->setStyleSheet("background-color: #f0f0f0; color: #666666; font-size: 10px; padding: 2px 6px; border-radius: 4px;");
            tagsLayout->addWidget(tag);
        }
        tagsLayout->addStretch();
        layout->addWidget(tagsRow);
    }

    setStyleSheet(R"(
        ProjectCard {
            background-color: #ffffff;
            border-radius: 12px;
            border: 1px solid #eeeeee;
        }
    )");

    auto shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(15);
    shadow->setOffset(0, 4);
    shadow->setColor(QColor(0, 0, 0, 20));
    setGraphicsEffect(shadow);
}

void ProjectCard::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton) {
        emit clicked(m_project);
    }
}

void ProjectCard::enterEvent(QEnterEvent* event)
{
    setStyleSheet(R"(
        ProjectCard {
            background-color: #ffffff;
            border-radius: 12px;
            border: 1px solid #dddddd;
        }
    )");
    move(pos().x(), pos().y() - 2);
}

void ProjectCard::leaveEvent(QEvent* event)
{
    setStyleSheet(R"(
        ProjectCard {
            background-color: #ffffff;
            border-radius: 12px;
            border: 1px solid #eeeeee;
        }
    )");
    move(pos().x(), pos().y() + 2);
}

Dashboard::Dashboard(Application* app, QWidget *parent)
    : QWidget(parent), m_app(app)
{
    SetupUI();
    ApplyStyles();
    Refresh();
}

void Dashboard::SetupUI()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(32, 32, 32, 0);
    mainLayout->setSpacing(24);

    // Top Bar
    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText("Search projects...");
    m_searchEdit->setFixedHeight(48);
    m_searchEdit->setFixedWidth(320);
    mainLayout->addWidget(m_searchEdit, 0, Qt::AlignLeft);

    // Scroll Area
    m_scrollArea = new QScrollArea(this);
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setFrameShape(QFrame::NoFrame);
    mainLayout->addWidget(m_scrollArea, 1);

    m_gridWidget = new QWidget();
    m_gridLayout = new QGridLayout(m_gridWidget);
    m_gridLayout->setContentsMargins(0, 0, 0, 32);
    m_gridLayout->setSpacing(16);
    m_gridLayout->setAlignment(Qt::AlignLeft | Qt::AlignTop);

    m_scrollArea->setWidget(m_gridWidget);

    connect(m_searchEdit, &QLineEdit::textChanged, this, &Dashboard::Refresh);
}

void Dashboard::ApplyStyles()
{
    setStyleSheet(R"(
        QLineEdit {
            background-color: #ffffff;
            border: none;
            border-radius: 8px;
            padding: 0 16px;
            font-size: 14px;
            color: #111111;
        }
    )");
}

void Dashboard::Refresh()
{
    while (QLayoutItem* item = m_gridLayout->takeAt(0)) {
        if (item->widget()) delete item->widget();
        delete item;
    }

    const auto& projects = m_app->GetProjectIndexer()->GetProjects();
    QString searchStr = m_searchEdit->text().toLower();

    int row = 0;
    int col = 0;
    int maxCols = 4; // Responsive columns based on width would be better

    for (const auto& p : projects) {
        if (!searchStr.isEmpty() && !QString::fromStdString(p.name).toLower().contains(searchStr)) {
            continue;
        }

        ProjectCard* card = new ProjectCard(p, this);
        connect(card, &ProjectCard::clicked, this, &Dashboard::projectSelected);
        m_gridLayout->addWidget(card, row, col);

        col++;
        if (col >= maxCols) {
            col = 0;
            row++;
        }
    }
}
