#pragma once

#include <QWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QButtonGroup>

class Sidebar : public QWidget
{
    Q_OBJECT

public:
    explicit Sidebar(QWidget *parent = nullptr);

signals:
    void navButtonClicked(int index);

private:
    void SetupUI();
    void ApplyStyles();

private:
    QVBoxLayout* m_layout;
    QButtonGroup* m_buttonGroup;
};
