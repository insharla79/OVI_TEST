#pragma once
#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class SystemLogView; }
QT_END_NAMESPACE

class LogWidget;

class SystemLogView : public QWidget
{
    Q_OBJECT

public:
    explicit SystemLogView(QWidget *parent = nullptr);
    ~SystemLogView();

    LogWidget *logWidget() const { return m_log; }

private:
    Ui::SystemLogView *ui;
    LogWidget         *m_log;
};
