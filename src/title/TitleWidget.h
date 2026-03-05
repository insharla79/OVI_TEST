#pragma once
#include <QWidget>
#include <QTimer>

QT_BEGIN_NAMESPACE
namespace Ui { class TitleWidget; }
QT_END_NAMESPACE

class ExitPopup;

class TitleWidget : public QWidget
{
    Q_OBJECT

public:
    explicit TitleWidget(QWidget *parent = nullptr);
    ~TitleWidget();

    void setSeqStatus(const QString &status);
    void setConnectionStatus(const QString &name, bool connected);

signals:
    void settingsRequested();

private slots:
    void updateDateTime();
    void onExitClicked();

private:
    Ui::TitleWidget *ui;
    QTimer          *m_timer;
    ExitPopup       *m_exitPopup;

    void setupConnectionGrid();
};
