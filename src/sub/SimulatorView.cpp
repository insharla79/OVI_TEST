#include "SimulatorView.h"
#include "ui_SimulatorView.h"

SimulatorView::SimulatorView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::SimulatorView)
{
    ui->setupUi(this);

    ui->lblImage->setStyleSheet("background-color: #000000; color: #333355; font-size: 14px;");
    ui->lblImage->setAlignment(Qt::AlignCenter);
    ui->lblImage->setText("Simulator Image");

    // Active filter toggle button style
    const QString filterOn  = "background-color: #1a3a1a; color: #4ade80; border: 1px solid #4ade80; border-radius: 4px; padding: 4px 8px;";
    const QString filterOff = "background-color: #16213e; color: #9090a0; border: 1px solid #0f3460; border-radius: 4px; padding: 4px 8px;";

    for (auto *btn : {ui->btnGaussian, ui->btnThreshold, ui->btnMorphology}) {
        btn->setCheckable(true);
        btn->setStyleSheet(filterOff);
        connect(btn, &QPushButton::toggled, [btn, filterOn, filterOff](bool checked) {
            btn->setStyleSheet(checked ? filterOn : filterOff);
        });
    }
}

SimulatorView::~SimulatorView()
{
    delete ui;
}
