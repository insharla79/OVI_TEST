#pragma once
#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class OVIWidget; }
QT_END_NAMESPACE

class TitleWidget;
class MainView;
class StatusWidget;
class SubWidget;

class OVIWidget : public QWidget
{
    Q_OBJECT

public:
    explicit OVIWidget(QWidget *parent = nullptr);
    ~OVIWidget();

private slots:
    void onSettingsRequested();

private:
    Ui::OVIWidget *ui;
    TitleWidget  *m_titleWidget;
    MainView     *m_mainView;
    StatusWidget *m_statusWidget;
    SubWidget    *m_subWidget;
};
