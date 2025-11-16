#ifndef WIDGETOVERLAY_H
#define WIDGETOVERLAY_H

#include <QWidget>
#include <QLabel>
#include <QPainter>

class WidgetOverlay : public QWidget
{
    Q_OBJECT

public:
    explicit WidgetOverlay(QWidget *parent = nullptr);
    void updateData(double cpu, double gpu);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    double cpuUsage;
    double gpuUsage;
    QLabel *cpuLabel;
    QLabel *gpuLabel;
};

#endif // WIDGETOVERLAY_H