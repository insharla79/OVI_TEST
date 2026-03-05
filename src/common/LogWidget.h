#pragma once
#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class LogWidget; }
QT_END_NAMESPACE

class LogWidget : public QWidget
{
    Q_OBJECT

public:
    enum class Level { Info, Warning, Error };

    explicit LogWidget(QWidget *parent = nullptr);
    ~LogWidget();

    void addLog(Level level, const QString &message);
    void clearLog();

private slots:
    void onFilterChanged();

private:
    Ui::LogWidget *ui;

    static QString levelToString(Level level);
    static QString levelToColor(Level level);
};
