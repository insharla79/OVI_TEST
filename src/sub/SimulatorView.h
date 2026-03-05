#pragma once
#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class SimulatorView; }
QT_END_NAMESPACE

class SimulatorView : public QWidget
{
    Q_OBJECT

public:
    explicit SimulatorView(QWidget *parent = nullptr);
    ~SimulatorView();

private:
    Ui::SimulatorView *ui;
};
