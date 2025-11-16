#include "WidgetOverlay.h"
#include <QVBoxLayout>
#include <QApplication>

WidgetOverlay::WidgetOverlay(QWidget *parent)
    : QWidget(parent), cpuUsage(0.0), gpuUsage(0.0)
{
    setWindowFlags(Qt::WindowStaysOnTopHint | Qt::FramelessWindowHint | Qt::WindowTransparentForInput);
    setAttribute(Qt::WA_TranslucentBackground);
    setFixedSize(200, 100);

    // Posisi di pojok kanan atas desktop
    move(QApplication::primaryScreen()->geometry().width() - width(), 0);

    cpuLabel = new QLabel("CPU: 0%", this);
    gpuLabel = new QLabel("GPU: 0%", this);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(cpuLabel);
    layout->addWidget(gpuLabel);
    setLayout(layout);

    // Style untuk transparansi
    setStyleSheet("QLabel { color: white; background: rgba(0,0,0,150); border: 1px solid black; padding: 5px; }");
}

void WidgetOverlay::updateData(double cpu, double gpu)
{
    cpuUsage = cpu;
    gpuUsage = gpu;
    cpuLabel->setText(QString("CPU: %1%").arg(cpu, 0, 'f', 1));
    gpuLabel->setText(QString("GPU: %1%").arg(gpu, 0, 'f', 1));
    update();  // Trigger repaint
}

void WidgetOverlay::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    // Background semi-transparan (opsional custom draw)
    painter.fillRect(rect(), QColor(0, 0, 0, 128));
    QWidget::paintEvent(event);
}