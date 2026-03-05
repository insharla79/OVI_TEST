#pragma once
#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class StatusWidget; }
QT_END_NAMESPACE

class StatusWidget : public QWidget
{
    Q_OBJECT

public:
    explicit StatusWidget(QWidget *parent = nullptr);
    ~StatusWidget();

    void setProgress(int value);
    void setDriveUsage(double usedGB, double totalGB);
    void setAutoDelete(bool enabled);
    void setDefectCount(int count);
    void setFPS(double fps);

private:
    Ui::StatusWidget *ui;
};
