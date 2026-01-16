#include "mainwindow.h"
#include "CpuInfo.h"
#include "MemoryInfo.h"
#include "titlebar.h"
#include <QVBoxLayout>
#include <QFont>
#include <QPushButton>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    // 전체 설정
    setWindowIcon(QIcon(":/Resources/SystemMonitor.ico"));
    setWindowFlags(Qt::Window | Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);

    resize(360, 220);

    // Title Bar
    TitleBar* titleBar = new TitleBar(this);

    // main content
    QWidget* widget = new QWidget(this);
    /// 투명하게 하기
    widget->setAttribute(Qt::WA_StyledBackground, true);
    setCentralWidget(widget);

    widget->setStyleSheet(R"(
        QWidget {
            background-color: rgba(30, 30, 30, 200);
            border-radius: 7px;
            color: #ffffff;
            font-family: "Segoe UI";
            font-size: 12px;
        }
        QLabel#Title {
            font-size: 16px;
            font-weight: bold;
        }
        QProgressBar {
            background-color: rgba(255,255,255,30);
            height: 14px;
            border-radius: 7px;
            background: #333;
            text-align: center;
        }
        QProgressBar::chunk {
            border-radius: 7px;
            background: qlineargradient(
                x1:0, y1:0, x2:1, y2:0,
                stop:0 rgba(61,174,233,200),
                stop:1 rgba(111,195,223,200)
            );
        }
    )");

    // component 조합
    QVBoxLayout* layout = new QVBoxLayout(widget);
    layout->setSpacing(0);
    layout->setContentsMargins(15,0,15,15);

    cpuLabel = new QLabel("CPU Usage: 0%");
    ramLabel = new QLabel("RAM Usage: 0%");

    QFont font;
    font.setPointSize(11);
    cpuLabel->setFont(font);
    ramLabel->setFont(font);

    /// 라벨 투명하게
    cpuLabel->setStyleSheet("background: transparent;");
    ramLabel->setStyleSheet("background: transparent;");

    cpuBar = new QProgressBar();
    ramBar = new QProgressBar();

    cpuBar->setRange(0,100);
    ramBar->setRange(0,100);

    layout->insertWidget(0, titleBar);
    layout->addWidget(cpuLabel);
    layout->addWidget(cpuBar);
    layout->addWidget(ramLabel);
    layout->addWidget(ramBar);

    timer  = new QTimer(parent);

    // event 연결
    connect(timer, &QTimer::timeout, this, &MainWindow::UpdateSystemInfo);
    connect(titleBar, &TitleBar::closeRequested, this, &QWidget::close);
    connect(titleBar, &TitleBar::minimizeRequested, this, &QWidget::showMinimized);
    timer->start(1000);
}

void MainWindow::UpdateSystemInfo() {
    double cpu = GetCpuUsage();
    auto mem = GetMemoryUsage();

    cpuLabel->setText(QString("CPU Usage: %1 %").arg(cpu, 0,'f',2));
    cpuBar->setValue((int)cpu);

    ramLabel->setText(
        QString("RAM Usage: %1 / %2 GB (%3 %)")
            .arg(mem.usedMB, 0, 'f', 2)
            .arg(mem.totalMB, 0, 'f', 2)
            .arg(mem.usagePercent, 0,'f', 1)
        );
    ramBar->setValue((int)mem.usagePercent);
}
