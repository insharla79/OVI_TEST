#pragma once
#include <QWidget>
#include <QPoint>

QT_BEGIN_NAMESPACE
namespace Ui { class SubWidget; }
QT_END_NAMESPACE

class MenuWidget;
class CameraView;
class SimulatorView;
class CommView;
class InterlockView;
class SystemLogView;
class SettingsView;

class SubWidget : public QWidget
{
    Q_OBJECT

public:
    explicit SubWidget(QWidget *parent = nullptr);
    ~SubWidget();

protected:
    void mousePressEvent(QMouseEvent *event)   override;
    void mouseMoveEvent(QMouseEvent *event)    override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    Ui::SubWidget  *ui;
    MenuWidget     *m_menu;
    CameraView     *m_cameraView;
    SimulatorView  *m_simulatorView;
    CommView       *m_commView;
    InterlockView  *m_interlockView;
    SystemLogView  *m_sysLogView;
    SettingsView   *m_settingsView;

    QPoint m_dragStart;
    bool   m_dragging = false;
};
