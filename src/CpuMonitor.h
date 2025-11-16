#ifndef CPU_MONITOR_H
#define CPU_MONITOR_H

#include <QObject>
#include <QTimer>

class CpuMonitor : public QObject
{
    Q_OBJECT

public:
    explicit CpuMonitor(QObject *parent = nullptr);
    double getCpuUsage();

private slots:
    void updateCpuData();

private:
    QTimer *timer;
    double currentUsage;
    // Placeholder untuk data CPU (idle, total ticks, etc.)
    quint64 prevIdle, prevTotal;
};

#endif // CPU_MONITOR_H