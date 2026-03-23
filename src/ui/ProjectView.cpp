#include "ProjectView.h"
#include "MainWindow.h"
#include "app/Application.h"
#include "core/MetadataEngine.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QGridLayout>
#include <QScrollArea>

ProjectView::ProjectView(Application* app, QWidget *parent)
    : QWidget(parent), m_app(app)
{
    SetupUI();
    ApplyStyles();
}

void ProjectView::SetupUI()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(32, 32, 32, 32);
    mainLayout->setSpacing(24);

    // Header
    QHBoxLayout* headerLayout = new QHBoxLayout();
    
    QPushButton* backBtn = new QPushButton("<", this);
    backBtn->setFixedSize(32, 32);
    headerLayout->addWidget(backBtn);

    QVBoxLayout* titleLayout = new QVBoxLayout();
    m_nameLabel = new QLabel("Project Name", this);
    m_nameLabel->setStyleSheet("font-weight: bold; font-size: 28px; color: #111111;");
    
    m_subLabel = new QLabel("Last opened: ...", this);
    m_subLabel->setStyleSheet("color: #666666; font-size: 14px;");
    
    titleLayout->addWidget(m_nameLabel);
    titleLayout->addWidget(m_subLabel);
    headerLayout->addLayout(titleLayout);
    headerLayout->addStretch();
    
    mainLayout->addLayout(headerLayout);

    // Content Area (Scrollable)
    QScrollArea* scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    
    QWidget* container = new QWidget();
    QVBoxLayout* contentLayout = new QVBoxLayout(container);
    contentLayout->setContentsMargins(0, 0, 0, 0);
    contentLayout->setSpacing(32);

    // METADATA SECTION
    QWidget* metaSection = new QWidget();
    QVBoxLayout* metaLayout = new QVBoxLayout(metaSection);
    QLabel* metaTitle = new QLabel("METADATA", this);
    metaTitle->setStyleSheet("font-weight: bold; font-size: 12px; color: #666666;");
    metaLayout->addWidget(metaTitle);

    QGridLayout* metaGrid = new QGridLayout();
    metaGrid->setSpacing(16);

    auto addField = [&](const QString& label, int row, int col) {
        QVBoxLayout* fieldLayout = new QVBoxLayout();
        QLabel* fieldLabel = new QLabel(label, this);
        fieldLabel->setStyleSheet("font-weight: bold; font-size: 10px; color: #666666;");
        QLineEdit* edit = new QLineEdit(this);
        edit->setFixedHeight(36);
        fieldLayout->addWidget(fieldLabel);
        fieldLayout->addWidget(edit);
        metaGrid->addLayout(fieldLayout, row, col);
        return edit;
    };

    m_hoursEdit = addField("HOURS WORKED", 0, 0);
    m_tagsEdit = addField("TAGS (COMMA SEPARATED)", 0, 1);
    
    metaLayout->addLayout(metaGrid);
    contentLayout->addWidget(metaSection);

    // NOTES SECTION
    QWidget* notesSection = new QWidget();
    QVBoxLayout* notesLayout = new QVBoxLayout(notesSection);
    QLabel* notesTitle = new QLabel("NOTES", this);
    notesTitle->setStyleSheet("font-weight: bold; font-size: 12px; color: #666666;");
    notesLayout->addWidget(notesTitle);

    m_notesArea = new QTextEdit(this);
    m_notesArea->setFixedHeight(160);
    notesLayout->addWidget(m_notesArea);
    
    contentLayout->addWidget(notesSection);
    contentLayout->addStretch();

    scroll->setWidget(container);
    mainLayout->addWidget(scroll);

    // Footer
    QPushButton* saveBtn = new QPushButton("Save Project", this);
    saveBtn->setFixedSize(140, 40);
    saveBtn->setStyleSheet(R"(
        QPushButton {
            background-color: #111111;
            color: #ffffff;
            border-radius: 8px;
            font-weight: bold;
        }
        QPushButton:hover {
            background-color: #333333;
        }
    )");
    mainLayout->addWidget(saveBtn, 0, Qt::AlignLeft);

    connect(backBtn, &QPushButton::clicked, [this] { 
        MainWindow* mw = dynamic_cast<MainWindow*>(window());
        if (mw) mw->SwitchView(0); 
    });
    connect(saveBtn, &QPushButton::clicked, this, &ProjectView::SaveChanges);
}

void ProjectView::ApplyStyles()
{
    setStyleSheet(R"(
        QLineEdit, QTextEdit {
            background-color: #ffffff;
            border: 1px solid #eeeeee;
            border-radius: 8px;
            padding: 8px;
            font-size: 14px;
            color: #111111;
        }
        QLineEdit:focus, QTextEdit:focus {
            border: 1px solid #111111;
        }
    )");
}

void ProjectView::SetProject(const Project& project)
{
    m_currentProject = project;
    m_nameLabel->setText(QString::fromStdString(project.name));
    m_subLabel->setText("Last opened: " + QString::fromStdString(project.lastModified));
    
    m_hoursEdit->setText(QString::number(project.metadata.hoursWorked));
    
    QString tags;
    for (size_t i = 0; i < project.metadata.tags.size(); ++i) {
        tags += QString::fromStdString(project.metadata.tags[i]) + (i == project.metadata.tags.size() - 1 ? "" : ", ");
    }
    m_tagsEdit->setText(tags);
    m_notesArea->setPlainText(QString::fromStdString(project.metadata.notes));
}

void ProjectView::SaveChanges()
{
    ProjectMetadata meta = m_currentProject.metadata;
    meta.notes = m_notesArea->toPlainText().toStdString();
    meta.hoursWorked = m_hoursEdit->text().toDouble();
    
    meta.tags.clear();
    QStringList tags = m_tagsEdit->text().split(',', Qt::SkipEmptyParts);
    for (const auto& t : tags) {
        std::string tag = t.trimmed().toStdString();
        if (!tag.empty()) meta.tags.push_back(tag);
    }

    m_app->GetMetadataEngine()->UpdateMetadata(m_currentProject.path, meta);
    m_app->GetProjectIndexer()->Scan();
    
    // Refresh dashboard and go back
    MainWindow* mw = dynamic_cast<MainWindow*>(window());
    if (mw) mw->SwitchView(0);
}
