#include "MainWindow.h"
#include "ui_MainWindow.h"

#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QTimer>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("CPU/GPU Monitor Mini - Config");
    resize(400, 300);

    // Inisialisasi monitors
    cpuMonitor = new CpuMonitor(this);
    gpuMonitor = new GpuMonitor(this);
    overlay = new WidgetOverlay(this);

    // Timer untuk update overlay setiap 1 detik
    updateTimer = new QTimer(this);
    connect(updateTimer, &QTimer::timeout, this, &MainWindow::updateOverlay);

    // Tombol Start / Stop Overlay
    QPushButton *startBtn = new QPushButton("Start Overlay", this);
    QPushButton *stopBtn = new QPushButton("Stop Overlay", this);
    connect(startBtn, &QPushButton::clicked, this, &MainWindow::onStartMonitoring);
    connect(stopBtn, &QPushButton::clicked, this, &MainWindow::onStopMonitoring);

    // Pastikan central widget punya layout
    QWidget *central = new QWidget(this);
    setCentralWidget(central);
    QVBoxLayout *layout = new QVBoxLayout;
    layout->addWidget(startBtn);
    layout->addWidget(stopBtn);
    central->setLayout(layout);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onStartMonitoring()
{
    updateTimer->start(1000);  // update tiap 1 detik
    overlay->show();
}

void MainWindow::onStopMonitoring()
{
    updateTimer->stop();
    overlay->hide();
}

void MainWindow::updateOverlay()
{
    double cpuUsage = cpuMonitor->getCpuUsage();
    double gpuUsage = gpuMonitor->getGpuUsage();
    overlay->updateData(cpuUsage, gpuUsage);
}
