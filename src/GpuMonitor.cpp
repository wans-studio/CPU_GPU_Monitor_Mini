#include "GpuMonitor.h"
#include <QProcess>
#include <QRegularExpression>

GpuMonitor::GpuMonitor(QObject *parent)
    : QObject(parent), currentUsage(0.0)
{
    process = new QProcess(this);
}

double GpuMonitor::getGpuUsage()
{
    // Query NVIDIA via nvidia-smi (asumsi NVIDIA GPU)
    process->start("nvidia-smi",
                   QStringList() << "--query-gpu=utilization.gpu"
                                 << "--format=csv,noheader,nounits");
    process->waitForFinished(2000);

    if (process->exitCode() == 0) {
        QString output = QString::fromUtf8(process->readAllStandardOutput()).trimmed();
        QRegularExpression rx("(\\d+)");
        QRegularExpressionMatch match = rx.match(output);
        if (match.hasMatch()) {
            currentUsage = match.captured(1).toDouble();
        } else {
            currentUsage = 0.0;
        }
    } else {
        // fallback AMD/Intel atau error
        currentUsage = 0.0;
    }
    return currentUsage;
}
