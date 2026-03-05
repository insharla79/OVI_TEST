#pragma once
#include <QDialog>

QT_BEGIN_NAMESPACE
namespace Ui { class HostConnPopup; }
QT_END_NAMESPACE

class HostConnPopup : public QDialog
{
    Q_OBJECT

public:
    explicit HostConnPopup(QWidget *parent = nullptr);
    ~HostConnPopup();

signals:
    void connectionAccepted(const QString &ip, int port);

private slots:
    void onTestClicked();
    void onConnectClicked();
    void onCancelClicked();

private:
    Ui::HostConnPopup *ui;
    void setTestResult(bool success);
};
