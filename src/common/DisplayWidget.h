#pragma once
#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class DisplayWidget; }
QT_END_NAMESPACE

class DisplayWidget : public QWidget
{
    Q_OBJECT

public:
    explicit DisplayWidget(QWidget *parent = nullptr);
    ~DisplayWidget();

    // Update the camera image (slot to connect to camera signal)
    void setCameraImage(int camIndex, const QImage &image);

private:
    Ui::DisplayWidget *ui;
};
