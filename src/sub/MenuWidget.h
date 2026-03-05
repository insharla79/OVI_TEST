#pragma once
#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class MenuWidget; }
QT_END_NAMESPACE

class MenuWidget : public QWidget
{
    Q_OBJECT

public:
    explicit MenuWidget(QWidget *parent = nullptr);
    ~MenuWidget();

signals:
    void pageChanged(int index);

private slots:
    void onMenuButtonClicked(int index);

private:
    Ui::MenuWidget *ui;
    void setActiveButton(int index);
};
