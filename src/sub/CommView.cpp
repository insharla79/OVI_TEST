#include "CommView.h"
#include "ui_CommView.h"
#include "../popup/HostConnPopup.h"

#include <QDateTime>
#include <QTableWidgetItem>

CommView::CommView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::CommView)
    , m_connPopup(nullptr)
{
    ui->setupUi(this);

    // Packet log table setup
    ui->tablePacket->setColumnCount(5);
    ui->tablePacket->setHorizontalHeaderLabels({"Time", "Direction", "Type", "Size", "Status"});
    ui->tablePacket->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    ui->tablePacket->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    ui->tablePacket->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    ui->tablePacket->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    ui->tablePacket->horizontalHeader()->setSectionResizeMode(4, QHeaderView::Stretch);
    ui->tablePacket->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tablePacket->setAlternatingRowColors(true);
    ui->tablePacket->verticalHeader()->setVisible(false);

    // IP label acts as a clickable link
    ui->lblIpPort->setCursor(Qt::PointingHandCursor);
    ui->lblIpPort->setStyleSheet("color: #7090b0; text-decoration: underline; cursor: pointer;");

    connect(ui->btnSend,  &QPushButton::clicked, this, &CommView::onSendClicked);
    connect(ui->btnClear, &QPushButton::clicked, this, &CommView::onClearClicked);

    // Install event filter to detect click on lblIpPort
    ui->lblIpPort->installEventFilter(this);

    setConnected(false);
}

CommView::~CommView()
{
    delete ui;
}

bool CommView::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == ui->lblIpPort && event->type() == QEvent::MouseButtonPress) {
        onIpLabelClicked();
        return true;
    }
    return QWidget::eventFilter(obj, event);
}

void CommView::setConnected(bool connected, const QString &ip, int port)
{
    m_connected = connected;
    if (connected) {
        ui->lblConnStatus->setText("Connected");
        ui->lblConnStatus->setStyleSheet(
            "color: #4ade80; background-color: #0d2e1a; border: 1px solid #4ade80; border-radius: 3px; padding: 2px 10px;");
        ui->lblIpPort->setText(QString("%1 : %2").arg(ip).arg(port));
    } else {
        ui->lblConnStatus->setText("Disconnected");
        ui->lblConnStatus->setStyleSheet(
            "color: #ef4444; background-color: #2e0d0d; border: 1px solid #ef4444; border-radius: 3px; padding: 2px 10px;");
        ui->lblIpPort->setText("--- : ---  (클릭하여 설정)");
    }
}

void CommView::onIpLabelClicked()
{
    if (!m_connPopup) {
        m_connPopup = new HostConnPopup(this);
        connect(m_connPopup, &HostConnPopup::connectionAccepted,
                [this](const QString &ip, int port) {
            setConnected(true, ip, port);
        });
    }
    m_connPopup->exec();
}

void CommView::onSendClicked()
{
    QString cmd = ui->editCommand->text().trimmed();
    if (cmd.isEmpty()) return;

    int row = ui->tablePacket->rowCount();
    ui->tablePacket->insertRow(row);

    QString timeStr = QDateTime::currentDateTime().toString("HH:mm:ss.zzz");
    ui->tablePacket->setItem(row, 0, new QTableWidgetItem(timeStr));
    ui->tablePacket->setItem(row, 1, new QTableWidgetItem("TX ▶"));
    ui->tablePacket->setItem(row, 2, new QTableWidgetItem("CMD"));
    ui->tablePacket->setItem(row, 3, new QTableWidgetItem(QString::number(cmd.size())));
    ui->tablePacket->setItem(row, 4, new QTableWidgetItem(m_connected ? "Sent" : "Error: Not connected"));

    auto *statusItem = ui->tablePacket->item(row, 4);
    if (statusItem) {
        statusItem->setForeground(m_connected ? QColor("#4ade80") : QColor("#ef4444"));
    }
    ui->tablePacket->scrollToBottom();
}

void CommView::onClearClicked()
{
    ui->tablePacket->setRowCount(0);
}
