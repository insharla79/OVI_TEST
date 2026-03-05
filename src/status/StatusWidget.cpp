#include "StatusWidget.h"
#include "ui_StatusWidget.h"

StatusWidget::StatusWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::StatusWidget)
{
    ui->setupUi(this);
}

StatusWidget::~StatusWidget()
{
    delete ui;
}

void StatusWidget::setProgress(int value)
{
    ui->progressBar->setValue(value);
    ui->lblProgress->setText(QString("Progress: %1%").arg(value));
}

void StatusWidget::setDriveUsage(double usedGB, double totalGB)
{
    ui->lblDrive->setText(QString("Drive: %1 / %2 GB")
        .arg(usedGB, 0, 'f', 1)
        .arg(totalGB, 0, 'f', 0));
}

void StatusWidget::setAutoDelete(bool enabled)
{
    ui->lblAutoDelete->setText(QString("Auto Delete: %1").arg(enabled ? "ON" : "OFF"));
    ui->lblAutoDelete->setStyleSheet(enabled
        ? "color: #4ade80; font-size: 11px;"
        : "color: #7090b0; font-size: 11px;");
}

void StatusWidget::setDefectCount(int count)
{
    ui->lblDefects->setText(QString("Defects: %1").arg(count));
    ui->lblDefects->setStyleSheet(count > 0
        ? "color: #ef4444; font-size: 11px; font-weight: bold;"
        : "color: #e0e0e0; font-size: 11px;");
}

void StatusWidget::setFPS(double fps)
{
    ui->lblFPS->setText(QString("FPS: %1").arg(fps, 0, 'f', 1));
}
