#pragma once
#include <QDialog>

QT_BEGIN_NAMESPACE
namespace Ui { class ExitPopup; }
QT_END_NAMESPACE

class ExitPopup : public QDialog
{
    Q_OBJECT

public:
    explicit ExitPopup(QWidget *parent = nullptr);
    ~ExitPopup();

private:
    Ui::ExitPopup *ui;
};
