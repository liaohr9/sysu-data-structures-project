#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "rollingboxy.h"
#include "ui_mainwindow.h"
#include "graph.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void countDist();

private:
    RollingBoxY* roll1, *roll2;
    Ui::MainWindow *ui;
    Graph* g;
};
#endif // MAINWINDOW_H
