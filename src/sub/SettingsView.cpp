#include "SettingsView.h"
#include "ui_SettingsView.h"
#include <QMessageBox>

SettingsView::SettingsView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::SettingsView)
{
    ui->setupUi(this);

    connect(ui->btnSave, &QPushButton::clicked, this, &SettingsView::onSaveClicked);
    connect(ui->btnLoad, &QPushButton::clicked, this, &SettingsView::onLoadClicked);

    // Monitor card styles (CPU/Mem/GPU/Disk)
    const QString cardStyle =
        "QWidget { background-color: #16213e; border: 1px solid #0f3460;"
        " border-radius: 6px; padding: 8px; }";
    ui->cardCPU->setStyleSheet(cardStyle);
    ui->cardMemory->setStyleSheet(cardStyle);
    ui->cardGPU->setStyleSheet(cardStyle);
    ui->cardDisk->setStyleSheet(cardStyle);
}

SettingsView::~SettingsView()
{
    delete ui;
}

void SettingsView::onSaveClicked()
{
    QMessageBox::information(this, "Settings", "설정이 저장되었습니다.");
}

void SettingsView::onLoadClicked()
{
    QMessageBox::information(this, "Settings", "설정을 불러왔습니다.");
}
