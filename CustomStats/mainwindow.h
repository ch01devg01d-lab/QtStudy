#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QProgressBar>
#include <QTimer>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void UpdateSystemInfo();

private:
    QLabel* cpuLabel;
    QLabel* ramLabel;

    QProgressBar* cpuBar;
    QProgressBar* ramBar;

    QTimer* timer;
};

#endif // MAINWINDOW_H
