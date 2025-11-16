#ifndef GPU_MONITOR_H
#define GPU_MONITOR_H

#include <QObject>
#include <QProcess>

class GpuMonitor : public QObject
{
    Q_OBJECT

public:
    explicit GpuMonitor(QObject *parent = nullptr);
    double getGpuUsage();

private:
    double currentUsage;
    QProcess *process;
};

#endif // GPU_MONITOR_H