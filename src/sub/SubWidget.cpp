#include "SubWidget.h"
#include "ui_SubWidget.h"
#include "MenuWidget.h"
#include "CameraView.h"
#include "SimulatorView.h"
#include "CommView.h"
#include "InterlockView.h"
#include "SystemLogView.h"
#include "SettingsView.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QStackedWidget>
#include <QMouseEvent>

SubWidget::SubWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::SubWidget)
{
    ui->setupUi(this);

    // Frameless, top-level window
    setWindowFlags(Qt::Window | Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground, false);
    resize(1100, 750);

    // Title bar close button
    connect(ui->btnClose, &QPushButton::clicked, this, &SubWidget::hide);

    // Menu
    m_menu = new MenuWidget(this);

    // Views
    m_cameraView    = new CameraView(this);
    m_simulatorView = new SimulatorView(this);
    m_commView      = new CommView(this);
    m_interlockView = new InterlockView(this);
    m_sysLogView    = new SystemLogView(this);
    m_settingsView  = new SettingsView(this);

    // Stacked widget
    ui->stackedWidget->addWidget(m_cameraView);
    ui->stackedWidget->addWidget(m_simulatorView);
    ui->stackedWidget->addWidget(m_commView);
    ui->stackedWidget->addWidget(m_interlockView);
    ui->stackedWidget->addWidget(m_sysLogView);
    ui->stackedWidget->addWidget(m_settingsView);
    ui->stackedWidget->setCurrentIndex(0);

    // Insert menu after title bar in layout
    auto *mainLayout = qobject_cast<QVBoxLayout*>(layout());
    if (mainLayout) {
        mainLayout->insertWidget(1, m_menu);
    }

    connect(m_menu, &MenuWidget::pageChanged,
            ui->stackedWidget, &QStackedWidget::setCurrentIndex);
}

SubWidget::~SubWidget()
{
    delete ui;
}

void SubWidget::mousePressEvent(QMouseEvent *event)
{
    // Only drag via title bar area
    if (ui->titleBar->geometry().contains(event->pos()) && event->button() == Qt::LeftButton) {
        m_dragging = true;
        m_dragStart = event->globalPos() - frameGeometry().topLeft();
    }
    QWidget::mousePressEvent(event);
}

void SubWidget::mouseMoveEvent(QMouseEvent *event)
{
    if (m_dragging && (event->buttons() & Qt::LeftButton)) {
        move(event->globalPos() - m_dragStart);
    }
    QWidget::mouseMoveEvent(event);
}

void SubWidget::mouseReleaseEvent(QMouseEvent *event)
{
    m_dragging = false;
    QWidget::mouseReleaseEvent(event);
}
