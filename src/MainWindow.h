#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include "CpuMonitor.h"
#include "GpuMonitor.h"
#include "WidgetOverlay.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onStartMonitoring();
    void onStopMonitoring();
    void updateOverlay();

private:
    Ui::MainWindow *ui;
    CpuMonitor *cpuMonitor;
    GpuMonitor *gpuMonitor;
    WidgetOverlay *overlay;
    QTimer *updateTimer;
};

#endif // MAINWINDOW_H