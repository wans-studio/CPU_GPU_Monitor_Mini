#include "CpuMonitor.h"
#include <QSysInfo>
#include <QFile>
#include <QTextStream>
#include <QThread>

#ifdef Q_OS_WIN
#include <windows.h>
#else
#include <unistd.h>
#endif

CpuMonitor::CpuMonitor(QObject *parent)
    : QObject(parent), currentUsage(0.0), prevIdle(0), prevTotal(0)
{
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &CpuMonitor::updateCpuData);
    timer->start(1000);  // Update setiap 1s
}

double CpuMonitor::getCpuUsage()
{
    return currentUsage;
}

void CpuMonitor::updateCpuData()
{
    // Sederhana: Di Linux gunakan /proc/stat; di Windows gunakan GetSystemTimes
#ifdef Q_OS_LINUX
    QFile file("/proc/stat");
    if (file.open(QIODevice::ReadOnly)) {
        QTextStream in(&file);
        QString line = in.readLine();
        QStringList parts = line.split(' ', QString::SkipEmptyParts);
        if (parts.size() >= 5) {
            quint64 user = parts[1].toULongLong();
            quint64 nice = parts[2].toULongLong();
            quint64 system = parts[3].toULongLong();
            quint64 idle = parts[4].toULongLong();
            quint64 total = user + nice + system + idle;
            if (prevTotal > 0) {
                quint64 totalDiff = total - prevTotal;
                quint64 idleDiff = idle - prevIdle;
                currentUsage = 100.0 * (1.0 - (double)idleDiff / totalDiff);
            }
            prevIdle = idle;
            prevTotal = total;
        }
        file.close();
    }
#elif defined(Q_OS_WIN)
    FILETIME idleTime, kernelTime, userTime;
    GetSystemTimes(&idleTime, &kernelTime, &userTime);
    ULARGE_INTEGER idle, kernel, user;
    idle.LowPart = idleTime.dwLowDateTime;
    idle.HighPart = idleTime.dwHighDateTime;
    // Hitung usage (simplified)
    currentUsage = 50.0;  // Placeholder; implement full calculation
#else
    currentUsage = 0.0;  // macOS placeholder
#endif
}