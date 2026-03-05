#include "LogWidget.h"
#include "ui_LogWidget.h"

#include <QDateTime>
#include <QTableWidgetItem>

LogWidget::LogWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::LogWidget)
{
    ui->setupUi(this);

    // Table setup
    ui->tableLog->setColumnCount(3);
    ui->tableLog->setHorizontalHeaderLabels({"Time", "Level", "Message"});
    ui->tableLog->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    ui->tableLog->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    ui->tableLog->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    ui->tableLog->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableLog->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableLog->setAlternatingRowColors(true);
    ui->tableLog->verticalHeader()->setVisible(false);

    connect(ui->editFilter,  &QLineEdit::textChanged, this, &LogWidget::onFilterChanged);
    connect(ui->cboLevel,    QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &LogWidget::onFilterChanged);
    connect(ui->btnClear,    &QPushButton::clicked, this, &LogWidget::clearLog);
}

LogWidget::~LogWidget()
{
    delete ui;
}

void LogWidget::addLog(Level level, const QString &message)
{
    int row = ui->tableLog->rowCount();
    ui->tableLog->insertRow(row);

    QString timeStr = QDateTime::currentDateTime().toString("HH:mm:ss.zzz");
    QString levelStr = levelToString(level);
    QString color = levelToColor(level);

    auto *itemTime  = new QTableWidgetItem(timeStr);
    auto *itemLevel = new QTableWidgetItem(levelStr);
    auto *itemMsg   = new QTableWidgetItem(message);

    itemLevel->setForeground(QColor(color));
    itemTime->setForeground(QColor("#7090b0"));

    ui->tableLog->setItem(row, 0, itemTime);
    ui->tableLog->setItem(row, 1, itemLevel);
    ui->tableLog->setItem(row, 2, itemMsg);
    ui->tableLog->scrollToBottom();

    // Apply filter
    onFilterChanged();
}

void LogWidget::clearLog()
{
    ui->tableLog->setRowCount(0);
}

void LogWidget::onFilterChanged()
{
    QString filterText  = ui->editFilter->text().toLower();
    QString filterLevel = ui->cboLevel->currentText();
    bool filterAll = (filterLevel == "ALL");

    for (int r = 0; r < ui->tableLog->rowCount(); ++r) {
        auto *levelItem = ui->tableLog->item(r, 1);
        auto *msgItem   = ui->tableLog->item(r, 2);
        if (!levelItem || !msgItem) continue;

        bool levelMatch = filterAll || levelItem->text() == filterLevel;
        bool textMatch  = filterText.isEmpty() || msgItem->text().toLower().contains(filterText);
        ui->tableLog->setRowHidden(r, !(levelMatch && textMatch));
    }
}

QString LogWidget::levelToString(Level level)
{
    switch (level) {
    case Level::Info:    return "INFO";
    case Level::Warning: return "WARNING";
    case Level::Error:   return "ERROR";
    }
    return "INFO";
}

QString LogWidget::levelToColor(Level level)
{
    switch (level) {
    case Level::Info:    return "#e0e0e0";
    case Level::Warning: return "#fbbf24";
    case Level::Error:   return "#ef4444";
    }
    return "#e0e0e0";
}
