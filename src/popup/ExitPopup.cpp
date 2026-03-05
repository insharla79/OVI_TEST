#include "ExitPopup.h"
#include "ui_ExitPopup.h"

#include <QApplication>

ExitPopup::ExitPopup(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ExitPopup)
{
    ui->setupUi(this);

    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    setModal(true);

    connect(ui->btnExit,   &QPushButton::clicked, this, []() { QApplication::quit(); });
    connect(ui->btnCancel, &QPushButton::clicked, this, &ExitPopup::reject);
}

ExitPopup::~ExitPopup()
{
    delete ui;
}
