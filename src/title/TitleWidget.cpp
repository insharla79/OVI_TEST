#include "TitleWidget.h"
#include "ui_TitleWidget.h"
#include "../popup/ExitPopup.h"

#include <QDateTime>
#include <QLabel>
#include <QGridLayout>

TitleWidget::TitleWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::TitleWidget)
    , m_timer(new QTimer(this))
    , m_exitPopup(nullptr)
{
    ui->setupUi(this);

    // Date/time timer
    connect(m_timer, &QTimer::timeout, this, &TitleWidget::updateDateTime);
    m_timer->start(1000);
    updateDateTime();

    // Buttons
    connect(ui->btnExit,     &QPushButton::clicked, this, &TitleWidget::onExitClicked);
    connect(ui->btnSettings, &QPushButton::clicked, this, &TitleWidget::settingsRequested);
}

TitleWidget::~TitleWidget()
{
    delete ui;
}

void TitleWidget::setSeqStatus(const QString &status)
{
    ui->lblSeqStatus->setText("Seq : " + status);
}

void TitleWidget::setConnectionStatus(const QString &name, bool connected)
{
    // Find the connection label by object name and update color
    QLabel *lbl = findChild<QLabel*>("conn_" + name);
    if (lbl) {
        lbl->setStyleSheet(connected
            ? "color: #4ade80; background-color: #0d2e1a; border: 1px solid #4ade80; border-radius: 3px; padding: 2px 6px;"
            : "color: #ef4444; background-color: #2e0d0d; border: 1px solid #ef4444; border-radius: 3px; padding: 2px 6px;");
    }
}

void TitleWidget::updateDateTime()
{
    ui->lblDateTime->setText(QDateTime::currentDateTime().toString("yyyy-MM-dd  HH:mm:ss"));
}

void TitleWidget::onExitClicked()
{
    if (!m_exitPopup) {
        m_exitPopup = new ExitPopup(this);
    }
    m_exitPopup->exec();
}
