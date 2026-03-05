#pragma once
#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class MainView; }
QT_END_NAMESPACE

class DisplayWidget;
class LogWidget;

class MainView : public QWidget
{
    Q_OBJECT

public:
    explicit MainView(QWidget *parent = nullptr);
    ~MainView();

    DisplayWidget *displayWidget() const { return m_display; }
    LogWidget     *logWidget()     const { return m_log; }

private:
    Ui::MainView  *ui;
    DisplayWidget *m_display;
    LogWidget     *m_log;
};
