#include "OVIWidget.h"
#include "ui_OVIWidget.h"
#include "MainView.h"
#include "../title/TitleWidget.h"
#include "../status/StatusWidget.h"
#include "../sub/SubWidget.h"

#include <QVBoxLayout>

OVIWidget::OVIWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::OVIWidget)
{
    ui->setupUi(this);

    setWindowTitle("OVI");

    m_titleWidget  = new TitleWidget(this);
    m_mainView     = new MainView(this);
    m_statusWidget = new StatusWidget(this);
    m_subWidget    = new SubWidget(nullptr); // 독립 창

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(m_titleWidget);
    layout->addWidget(m_mainView, 1);
    layout->addWidget(m_statusWidget);

    connect(m_titleWidget, &TitleWidget::settingsRequested,
            this, &OVIWidget::onSettingsRequested);

    resize(1920, 1080);
}

OVIWidget::~OVIWidget()
{
    delete m_subWidget;
    delete ui;
}

void OVIWidget::onSettingsRequested()
{
    m_subWidget->show();
    m_subWidget->raise();
    m_subWidget->activateWindow();
}
