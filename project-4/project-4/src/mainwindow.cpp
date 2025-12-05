#include "mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow) {
    ui->setupUi(this);
    // 创建 RollingBoxY 实例
    roll1 = new RollingBoxY(this);
    roll2 = new RollingBoxY(this);

    // 获取 horizontalLayout 布局
    QLayout *layout = ui->horizontalLayout;

    // 将 RollingBoxY 添加到 horizontalLayout 中
    if (layout) {
        layout->addWidget(roll1);
        layout->addWidget(roll2);
    }

    connect(ui->ContinueBtn, &QPushButton::pressed, this, &MainWindow::countDist);


    g = new Graph();
    g->loadTrain();

//    cout << "done" << endl;
}

void MainWindow::countDist() {
    int city1 = roll1->readValue();
    int city2 = roll2->readValue();

    cout << city1 << ' ' << city2 << endl;

    int dist = g->dijkstra_pq(city1, city2);
    ui->lineEdit->setText(QString::number(dist));
}

MainWindow::~MainWindow() {
    delete g;
    delete roll1;
    delete roll2;
    delete ui;
}

