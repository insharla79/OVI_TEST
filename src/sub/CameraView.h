#pragma once
#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class CameraView; }
QT_END_NAMESPACE

class CameraView : public QWidget
{
    Q_OBJECT

public:
    explicit CameraView(QWidget *parent = nullptr);
    ~CameraView();

private slots:
    void onLiveClicked();
    void onStopClicked();
    void onGrabClicked();
    void onSaveClicked();

private:
    Ui::CameraView *ui;
    void updateParamPanel(int camIndex);
};
