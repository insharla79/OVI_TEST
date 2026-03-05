#include "DisplayWidget.h"
#include "ui_DisplayWidget.h"

#include <QImage>
#include <QPixmap>

DisplayWidget::DisplayWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::DisplayWidget)
{
    ui->setupUi(this);

    // Initial placeholder text for each camera view
    const QString style = "background-color: #000000; color: #333355; font-size: 14px;";
    const Qt::AlignmentFlag align = Qt::AlignCenter;

    ui->lblCam1->setStyleSheet(style);
    ui->lblCam1->setAlignment(align);
    ui->lblCam1->setText("Camera 1");

    ui->lblCam2->setStyleSheet(style);
    ui->lblCam2->setAlignment(align);
    ui->lblCam2->setText("Camera 2");

    ui->lblCam3->setStyleSheet(style);
    ui->lblCam3->setAlignment(align);
    ui->lblCam3->setText("Camera 3");

    ui->lblCam4->setStyleSheet(style);
    ui->lblCam4->setAlignment(align);
    ui->lblCam4->setText("Camera 4");
}

DisplayWidget::~DisplayWidget()
{
    delete ui;
}

void DisplayWidget::setCameraImage(int camIndex, const QImage &image)
{
    QPixmap pm = QPixmap::fromImage(image);
    switch (camIndex) {
    case 1: ui->lblCam1->setPixmap(pm.scaled(ui->lblCam1->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation)); break;
    case 2: ui->lblCam2->setPixmap(pm.scaled(ui->lblCam2->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation)); break;
    case 3: ui->lblCam3->setPixmap(pm.scaled(ui->lblCam3->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation)); break;
    case 4: ui->lblCam4->setPixmap(pm.scaled(ui->lblCam4->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation)); break;
    }
}
