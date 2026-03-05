#include "InterlockView.h"
#include "ui_InterlockView.h"

#include <QTableWidgetItem>
#include <QRadioButton>
#include <QWidget>
#include <QHBoxLayout>
#include <QMessageBox>

InterlockView::InterlockView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::InterlockView)
{
    ui->setupUi(this);
    setupTable();

    connect(ui->btnSave, &QPushButton::clicked, this, &InterlockView::onSaveClicked);
    connect(ui->btnLoad, &QPushButton::clicked, this, &InterlockView::onLoadClicked);
}

InterlockView::~InterlockView()
{
    delete ui;
}

void InterlockView::setupTable()
{
    struct InterlockItem {
        QString name;
        QString param;
        QString defaultVal;
    };

    static const QList<InterlockItem> items = {
        {"Heartbeat",         "Interval (ms)", "1000"},
        {"Time Out",          "Time (ms)",     "5000"},
        {"Light Interlock",   "Min",           "100"},
        {"Light Interlock",   "Max",           "4000"},
        {"Result Fail",       "Count",         "5"},
        {"Count Interlock",   "Count",         "10"},
    };

    auto *table = ui->tableInterlock;
    table->setColumnCount(4);
    table->setHorizontalHeaderLabels({"Item", "Parameter", "Value", "Used/Unused"});
    table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    table->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setAlternatingRowColors(true);
    table->verticalHeader()->setVisible(false);
    table->setRowCount(items.size());

    for (int r = 0; r < items.size(); ++r) {
        table->setItem(r, 0, new QTableWidgetItem(items[r].name));
        table->setItem(r, 1, new QTableWidgetItem(items[r].param));
        table->setItem(r, 2, new QTableWidgetItem(items[r].defaultVal));
        table->item(r, 2)->setFlags(table->item(r, 2)->flags() | Qt::ItemIsEditable);

        // Radio buttons for Used/Unused
        auto *cell   = new QWidget(table);
        auto *layout = new QHBoxLayout(cell);
        auto *rbUsed   = new QRadioButton("Used",   cell);
        auto *rbUnused = new QRadioButton("Unused", cell);
        rbUsed->setChecked(true);
        rbUsed->setStyleSheet("color: #e0e0e0;");
        rbUnused->setStyleSheet("color: #e0e0e0;");
        layout->addWidget(rbUsed);
        layout->addWidget(rbUnused);
        layout->setContentsMargins(4, 0, 4, 0);
        table->setCellWidget(r, 3, cell);
    }
}

void InterlockView::onSaveClicked()
{
    QMessageBox::information(this, "Interlock", "Interlock 설정이 저장되었습니다.");
}

void InterlockView::onLoadClicked()
{
    QMessageBox::information(this, "Interlock", "Interlock 설정을 불러왔습니다.");
}
