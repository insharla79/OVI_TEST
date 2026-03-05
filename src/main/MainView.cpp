#include "MainView.h"
#include "ui_MainView.h"
#include "../common/DisplayWidget.h"
#include "../common/LogWidget.h"

#include <QSplitter>
#include <QVBoxLayout>

MainView::MainView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MainView)
    , m_display(new DisplayWidget(this))
    , m_log(new LogWidget(this))
{
    ui->setupUi(this);

    auto *splitter = new QSplitter(Qt::Vertical, this);
    splitter->addWidget(m_display);
    splitter->addWidget(m_log);
    splitter->setStretchFactor(0, 3);
    splitter->setStretchFactor(1, 1);
    splitter->setSizes({700, 250});

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(splitter);
}

MainView::~MainView()
{
    delete ui;
}
