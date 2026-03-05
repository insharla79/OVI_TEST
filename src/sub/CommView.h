#pragma once
#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class CommView; }
QT_END_NAMESPACE

class HostConnPopup;

class CommView : public QWidget
{
    Q_OBJECT

public:
    explicit CommView(QWidget *parent = nullptr);
    ~CommView();

    void setConnected(bool connected, const QString &ip = "", int port = 0);

protected:
    bool eventFilter(QObject *obj, QEvent *event) override;

private slots:
    void onIpLabelClicked();
    void onSendClicked();
    void onClearClicked();

private:
    Ui::CommView *ui;
    HostConnPopup *m_connPopup;
    bool m_connected = false;
};
