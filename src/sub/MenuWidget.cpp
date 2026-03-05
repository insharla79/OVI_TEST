#include "MenuWidget.h"
#include "ui_MenuWidget.h"

#include <QButtonGroup>

MenuWidget::MenuWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MenuWidget)
{
    ui->setupUi(this);

    auto *group = new QButtonGroup(this);
    group->addButton(ui->btnCamera,     0);
    group->addButton(ui->btnSimulator,  1);
    group->addButton(ui->btnComm,       2);
    group->addButton(ui->btnInterlock,  3);
    group->addButton(ui->btnSystemLog,  4);
    group->addButton(ui->btnSettings,   5);

    // buttonClicked(int) works on Qt 5.6+ (idClicked is Qt 5.15+ only)
    connect(group, SIGNAL(buttonClicked(int)),
            this,  SLOT(onMenuButtonClicked(int)));

    // Activate first button
    ui->btnCamera->setChecked(true);
    setActiveButton(0);
}

MenuWidget::~MenuWidget()
{
    delete ui;
}

void MenuWidget::onMenuButtonClicked(int index)
{
    setActiveButton(index);
    emit pageChanged(index);
}

void MenuWidget::setActiveButton(int index)
{
    const QString active   = "background-color: #505050; color: #00b4d8; border-bottom: 3px solid #00b4d8; border-radius: 0px; font-weight: bold;";
    const QString inactive = "background-color: #3c3c3c; color: #a0a0a0; border-bottom: 3px solid transparent; border-radius: 0px;";

    ui->btnCamera->setStyleSheet(    index == 0 ? active : inactive);
    ui->btnSimulator->setStyleSheet( index == 1 ? active : inactive);
    ui->btnComm->setStyleSheet(      index == 2 ? active : inactive);
    ui->btnInterlock->setStyleSheet( index == 3 ? active : inactive);
    ui->btnSystemLog->setStyleSheet( index == 4 ? active : inactive);
    ui->btnSettings->setStyleSheet(  index == 5 ? active : inactive);
}
