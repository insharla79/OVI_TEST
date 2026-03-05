#pragma once
#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class InterlockView; }
QT_END_NAMESPACE

class InterlockView : public QWidget
{
    Q_OBJECT

public:
    explicit InterlockView(QWidget *parent = nullptr);
    ~InterlockView();

private slots:
    void onSaveClicked();
    void onLoadClicked();

private:
    Ui::InterlockView *ui;
    void setupTable();
};
