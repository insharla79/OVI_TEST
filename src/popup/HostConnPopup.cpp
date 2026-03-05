#include "HostConnPopup.h"
#include "ui_HostConnPopup.h"

#include <QTimer>
#include <QTcpSocket>

HostConnPopup::HostConnPopup(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::HostConnPopup)
{
    ui->setupUi(this);

    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    setModal(true);

    ui->btnConnect->setEnabled(false);

    connect(ui->btnTest,    &QPushButton::clicked, this, &HostConnPopup::onTestClicked);
    connect(ui->btnConnect, &QPushButton::clicked, this, &HostConnPopup::onConnectClicked);
    connect(ui->btnCancel,  &QPushButton::clicked, this, &HostConnPopup::onCancelClicked);

    // Re-disable connect button if IP/port changed
    connect(ui->editIP,   &QLineEdit::textChanged,  [this](){ ui->btnConnect->setEnabled(false); ui->lblTestResult->clear(); });
    connect(ui->spnPort,  QOverload<int>::of(&QSpinBox::valueChanged), [this](){ ui->btnConnect->setEnabled(false); ui->lblTestResult->clear(); });
}

HostConnPopup::~HostConnPopup()
{
    delete ui;
}

void HostConnPopup::onTestClicked()
{
    ui->btnTest->setEnabled(false);
    ui->lblTestResult->setText("연결 시도 중...");
    ui->lblTestResult->setStyleSheet("color: #fbbf24;");

    QString ip = ui->editIP->text().trimmed();
    int port   = ui->spnPort->value();

    // Quick TCP connection test
    auto *socket = new QTcpSocket(this);
    socket->connectToHost(ip, static_cast<quint16>(port));

    auto *timer = new QTimer(this);
    timer->setSingleShot(true);
    timer->start(3000);

    connect(socket, &QTcpSocket::connected, [this, socket, timer]() {
        timer->stop();
        socket->disconnectFromHost();
        socket->deleteLater();
        setTestResult(true);
        ui->btnTest->setEnabled(true);
    });
    connect(socket, &QTcpSocket::errorOccurred, [this, socket, timer]() {
        timer->stop();
        socket->deleteLater();
        setTestResult(false);
        ui->btnTest->setEnabled(true);
    });
    connect(timer, &QTimer::timeout, [this, socket]() {
        socket->abort();
        socket->deleteLater();
        setTestResult(false);
        ui->btnTest->setEnabled(true);
    });
}

void HostConnPopup::onConnectClicked()
{
    emit connectionAccepted(ui->editIP->text().trimmed(), ui->spnPort->value());
    accept();
}

void HostConnPopup::onCancelClicked()
{
    reject();
}

void HostConnPopup::setTestResult(bool success)
{
    if (success) {
        ui->lblTestResult->setText("✔ 연결 성공");
        ui->lblTestResult->setStyleSheet("color: #4ade80; font-weight: bold;");
        ui->btnConnect->setEnabled(true);
    } else {
        ui->lblTestResult->setText("✘ 연결 실패");
        ui->lblTestResult->setStyleSheet("color: #ef4444; font-weight: bold;");
        ui->btnConnect->setEnabled(false);
    }
}
