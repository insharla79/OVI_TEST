#include "SystemLogView.h"
#include "ui_SystemLogView.h"
#include "../common/LogWidget.h"

#include <QVBoxLayout>
#include <QLabel>

SystemLogView::SystemLogView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::SystemLogView)
    , m_log(new LogWidget(this))
{
    ui->setupUi(this);

    // Add log widget to the log area
    auto *logLayout = qobject_cast<QVBoxLayout*>(ui->grpLog->layout());
    if (logLayout) {
        logLayout->addWidget(m_log);
    }

    // Setup alarm monitor sections
    ui->lblCritical->setStyleSheet(
        "background-color: #3a0d0d; color: #ef4444; border: 1px solid #7f1d1d;"
        "border-radius: 4px; padding: 4px 8px; font-weight: bold;");
    ui->lblWarning->setStyleSheet(
        "background-color: #3a2a0d; color: #fbbf24; border: 1px solid #7f5a00;"
        "border-radius: 4px; padding: 4px 8px; font-weight: bold;");
    ui->lblInfo->setStyleSheet(
        "background-color: #0d1a3a; color: #60a5fa; border: 1px solid #1d4ed8;"
        "border-radius: 4px; padding: 4px 8px; font-weight: bold;");
}

SystemLogView::~SystemLogView()
{
    delete ui;
}
