#include "CameraView.h"
#include "ui_CameraView.h"

CameraView::CameraView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::CameraView)
{
    ui->setupUi(this);

    connect(ui->btnLive, &QPushButton::clicked, this, &CameraView::onLiveClicked);
    connect(ui->btnStop, &QPushButton::clicked, this, &CameraView::onStopClicked);
    connect(ui->btnGrab, &QPushButton::clicked, this, &CameraView::onGrabClicked);
    connect(ui->btnSave, &QPushButton::clicked, this, &CameraView::onSaveClicked);

    connect(ui->tabCamParams, &QTabWidget::currentChanged,
            this, &CameraView::updateParamPanel);

    // Camera view placeholder style
    ui->lblCamPreview->setStyleSheet("background-color: #000000; color: #333355; font-size: 14px;");
    ui->lblCamPreview->setAlignment(Qt::AlignCenter);
    ui->lblCamPreview->setText("Camera Preview");
}

CameraView::~CameraView()
{
    delete ui;
}

void CameraView::onLiveClicked()
{
    ui->btnLive->setEnabled(false);
    ui->btnStop->setEnabled(true);
    ui->lblStatus->setText("Status: LIVE");
    ui->lblStatus->setStyleSheet("color: #4ade80; font-weight: bold;");
}

void CameraView::onStopClicked()
{
    ui->btnLive->setEnabled(true);
    ui->btnStop->setEnabled(false);
    ui->lblStatus->setText("Status: STOP");
    ui->lblStatus->setStyleSheet("color: #fbbf24; font-weight: bold;");
}

void CameraView::onGrabClicked()
{
    ui->lblStatus->setText("Status: GRAB");
    ui->lblStatus->setStyleSheet("color: #00b4d8; font-weight: bold;");
}

void CameraView::onSaveClicked()
{
    ui->lblStatus->setText("Status: SAVE");
    ui->lblStatus->setStyleSheet("color: #a78bfa; font-weight: bold;");
}

void CameraView::updateParamPanel(int camIndex)
{
    Q_UNUSED(camIndex)
    // Restore saved parameters per camera tab when implemented
}
