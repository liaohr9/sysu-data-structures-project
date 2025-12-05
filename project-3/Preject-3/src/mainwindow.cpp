#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QFont>
#include <QTextEdit>
//#include <QScriptEngine>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow) {
    ui->setupUi(this);

    ui->lineEdit->setMinimumHeight(60);
    ui->lineEdit->setMaximumHeight(60);
    QFont linefont = ui->lineEdit->font();
    linefont.setPointSize(15);
    linefont.setBold(true);
    ui->lineEdit->setFont(linefont);

    // Connect number buttons
    connect(ui->btn1, &QPushButton::clicked, this, [this]() { onNumberButtonClicked("1"); });
    connect(ui->btn2, &QPushButton::clicked, this, [this]() { onNumberButtonClicked("2"); });
    connect(ui->btn3, &QPushButton::clicked, this, [this]() { onNumberButtonClicked("3"); });
    connect(ui->btn4, &QPushButton::clicked, this, [this]() { onNumberButtonClicked("4"); });
    connect(ui->btn5, &QPushButton::clicked, this, [this]() { onNumberButtonClicked("5"); });
    connect(ui->btn6, &QPushButton::clicked, this, [this]() { onNumberButtonClicked("6"); });
    connect(ui->btn7, &QPushButton::clicked, this, [this]() { onNumberButtonClicked("7"); });
    connect(ui->btn8, &QPushButton::clicked, this, [this]() { onNumberButtonClicked("8"); });
    connect(ui->btn9, &QPushButton::clicked, this, [this]() { onNumberButtonClicked("9"); });
    connect(ui->btn0, &QPushButton::clicked, this, [this]() { onNumberButtonClicked("0"); });

    // Connect operator buttons
    connect(ui->btnAdd, &QPushButton::clicked, this, [this]() { onOperatorButtonClicked("+"); });
    connect(ui->btnMinus, &QPushButton::clicked, this, [this]() { onOperatorButtonClicked("-"); });
    connect(ui->btnMul, &QPushButton::clicked, this, [this]() { onOperatorButtonClicked("*"); });
    connect(ui->btnDiv, &QPushButton::clicked, this, [this]() { onOperatorButtonClicked("/"); });

    // Connect other buttons
    connect(ui->btnShowTree, &QPushButton::clicked, this, &MainWindow::showTree);
    connect(ui->btnEqual, &QPushButton::clicked, this, &MainWindow::onEqualButtonClicked);
    connect(ui->btnClear, &QPushButton::clicked, this, &MainWindow::onClearButtonClicked);
    connect(ui->btnPrefix, &QPushButton::clicked, this, &MainWindow::onPrefixButtonClicked);
    connect(ui->btnInfix, &QPushButton::clicked, this, &MainWindow::onInfixButtonClicked);
    connect(ui->btnAssign, &QPushButton::clicked, this, &MainWindow::onAssignButtonClicked);
    connect(ui->btnMergeCon, &QPushButton::clicked, this, &MainWindow::onMergeConstantButtonClicked);
    connect(ui->btnDiff, &QPushButton::clicked, this, &MainWindow::onDiffButtonClicked);
    connect(ui->btnTrian, &QPushButton::clicked, this, &MainWindow::onTriButtonClicked);

    // Connect menu actions
    connect(ui->actionClose, &QAction::triggered, this, &MainWindow::onActionCloseTriggered);
    connect(ui->actionRefresh, &QAction::triggered, this, &MainWindow::onActionRefreshTriggered);
    connect(ui->actionUndo, &QAction::triggered, this, &MainWindow::onActionUndoTriggered);
    connect(ui->actionRedo, &QAction::triggered, this, &MainWindow::onActionRedoTriggered);
    connect(ui->actionAbout, &QAction::triggered, this, &MainWindow::onHelpClicked);

    connect(ui->lineEdit, &QLineEdit::textChanged, this, &MainWindow::onTextChanged);

    exp = new Expression();
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::onNumberButtonClicked(const QString &number) {
    exp->status = EDIT;
    ui->lineEdit->setText(ui->lineEdit->text() + number);
}

void MainWindow::onOperatorButtonClicked(const QString &operatorSymbol) {
    exp->status = EDIT;
    ui->lineEdit->setText(ui->lineEdit->text() + operatorSymbol);
}

void MainWindow::onEqualButtonClicked() {
    try{
        if (exp->status == EDIT) {
            exp->freeTree(exp->expressionTree);
            QString infix = ui->lineEdit->text();
            exp->setExp(infix);
            ui->lineEdit->setText(exp->toInfix());
            exp->status = RESULT;
        } else {
            onMergeConstantButtonClicked();
        }
    } catch (const char* msg) {
        Exception(msg);
    }
}

void MainWindow::onClearButtonClicked() {
    ui->lineEdit->clear();
    delete exp;
    exp = new Expression();
}

void MainWindow::onPrefixButtonClicked() {
    QString prefix = exp->recur2prefix(exp->expressionTree);
    ui->lineEdit->setText(prefix);
    if (!exp->history.empty() && exp->history.top() != prefix) {
        exp->history.push(prefix);
    }
    exp->status = RESULT;
}

void MainWindow::onInfixButtonClicked() {
    ui->lineEdit->setText(exp->toInfix());
}

void MainWindow::onAssignButtonClicked() {
    // 创建一个新的 QDialog
    QDialog assignDialog(this);
    assignDialog.setWindowTitle("Assign Variable");

    // 创建两个 QLineEdit 用于输入变量名和数值
    QLineEdit *variableNameEdit = new QLineEdit(&assignDialog);
    QLineEdit *variableValueEdit = new QLineEdit(&assignDialog);

    // 创建标签用于描述输入框
    QLabel *variableNameLabel = new QLabel("Variable Name:", &assignDialog);
    QLabel *variableValueLabel = new QLabel("Variable Value:", &assignDialog);

    // 创建确认按钮
    QPushButton *confirmButton = new QPushButton("Confirm", &assignDialog);

    // 连接确认按钮的点击信号到槽函数
    QObject::connect(confirmButton, &QPushButton::clicked, &assignDialog, &QDialog::accept);

    // 创建布局
    QVBoxLayout *mainLayout = new QVBoxLayout(&assignDialog);
    QHBoxLayout *nameLayout = new QHBoxLayout();
    QHBoxLayout *valueLayout = new QHBoxLayout();

    // 将标签和输入框添加到水平布局中
    nameLayout->addWidget(variableNameLabel);
    nameLayout->addWidget(variableNameEdit);
    valueLayout->addWidget(variableValueLabel);
    valueLayout->addWidget(variableValueEdit);

    // 将水平布局添加到主布局中
    mainLayout->addLayout(nameLayout);
    mainLayout->addLayout(valueLayout);
    mainLayout->addWidget(confirmButton);

    QString varName, varValue;

    // 显示对话框并等待用户操作
    if (assignDialog.exec() == QDialog::Accepted) {
        // 获取用户输入的变量名和数值
        varName = variableNameEdit->text();
        varValue = variableValueEdit->text();
    }
    exp->assign(varName, varValue.toInt());
    ui->lineEdit->setText(exp->toInfix());
    exp->status = RESULT;
}

void MainWindow::onMergeConstantButtonClicked() {
    try {
        exp->MergeConstant();
        //    qDebug("done");
        ui->lineEdit->setText(exp->getInfix());
        exp->status = RESULT;
    } catch (const char* msg) {
        Exception(msg);
        exp->status = ERROR;
    }
}

void MainWindow::onDiffButtonClicked() {
//    QMessageBox::information(this, "Diff", "Diff button clicked");
    // 创建一个新的 QDialog
    QDialog assignDialog(this);
    assignDialog.setWindowTitle("Assign Variable");

    // 创建两个 QLineEdit 用于输入变量名和数值
    QLineEdit *variableNameEdit = new QLineEdit(&assignDialog);
//    QLineEdit *variableValueEdit = new QLineEdit(&assignDialog);

    // 创建标签用于描述输入框
    QLabel *variableNameLabel = new QLabel("Variable Name:", &assignDialog);
//    QLabel *variableValueLabel = new QLabel("Variable Value:", &assignDialog);

    // 创建确认按钮
    QPushButton *confirmButton = new QPushButton("Confirm", &assignDialog);

    // 连接确认按钮的点击信号到槽函数
    QObject::connect(confirmButton, &QPushButton::clicked, &assignDialog, &QDialog::accept);

    // 创建布局
    QVBoxLayout *mainLayout = new QVBoxLayout(&assignDialog);
    QHBoxLayout *nameLayout = new QHBoxLayout();
//    QHBoxLayout *valueLayout = new QHBoxLayout();

    // 将标签和输入框添加到水平布局中
    nameLayout->addWidget(variableNameLabel);
    nameLayout->addWidget(variableNameEdit);
//    valueLayout->addWidget(variableValueLabel);
//    valueLayout->addWidget(variableValueEdit);

    // 将水平布局添加到主布局中
    mainLayout->addLayout(nameLayout);
//    mainLayout->addLayout(valueLayout);
    mainLayout->addWidget(confirmButton);

    QString varName, varValue;

    // 显示对话框并等待用户操作
    if (assignDialog.exec() == QDialog::Accepted) {
        // 获取用户输入的变量名和数值
        varName = variableNameEdit->text();
//        varValue = variableValueEdit->text();
    }
    exp->partial(exp->expressionTree, varName);
    ui->lineEdit->setText(exp->toInfix());

    exp->status = RESULT;
}

void MainWindow::onTriButtonClicked() {
    QMessageBox::information(this, "Tri", "Tri button clicked");
}

void MainWindow::onActionCloseTriggered() {
    this->close();
}

void MainWindow::onActionRefreshTriggered() {
    onClearButtonClicked();
}

void MainWindow::onActionUndoTriggered() {
    try {
        if (exp->history.size() > 1) {
            int tmp = exp->status;
            exp->status = REDOUNDO;
            exp->undoContainer.push(exp->history.top());
            exp->history.pop();
            exp->setExp(exp->history.top());
            ui->lineEdit->setText(exp->toInfix());
            exp->status = tmp;
        }
    } catch (const char* msg) {
        Exception(msg);
    }
}

void MainWindow::onActionRedoTriggered() {
    try {
        if (exp->undoContainer.size() > 0) {
            int tmp = exp->status;
            exp->status = REDOUNDO;
            exp->history.push(exp->undoContainer.top());
            exp->undoContainer.pop();
            exp->setExp(exp->history.top());
            ui->lineEdit->setText(exp->toInfix());
            exp->status = tmp;
        }
    } catch (const char* msg) {
        Exception(msg);
    }

}

void MainWindow::Exception(const char* msg) {
    ui->lineEdit->setText(msg);
}

void MainWindow::showTree() {
    visualizer.setTree(exp->expressionTree);
    visualizer.draw();
    visualizer.show();
}

void MainWindow::onTextChanged() {
    exp->status = EDIT;
}

void MainWindow::onHelpClicked() {
    QDialog helpDialog(this);
    helpDialog.setWindowTitle("Help Document");
    helpDialog.setFixedSize(this->size()); // 设置帮助文档窗口大小与主窗口一致

    QTextEdit helpText(&helpDialog);
//    helpText->setWordWrap(true);
    helpText.setText(
        "### 帮助文档\n\n"
        "#### 1. 项目概述\n\n"
        "本项目是一个基于Qt框架开发的计算器应用，旨在提供基本的数学计算功能，包括加、减、乘、除等基本运算，以及复杂的表达式解析、表达式树可视化、变量赋值、常量合并、求导功能、三角函数计算、撤销与重做、主题切换和帮助文档等功能。该计算器适用于处理各种数学表达式和计算需求。\n\n"
        "#### 2. 主要功能\n\n"
        "##### 2.1 基本计算功能\n\n"
        "- **加法**：支持两个数的加法运算。\n"
        "- **减法**：支持两个数的减法运算。\n"
        "- **乘法**：支持两个数的乘法运算。\n"
        "- **除法**：支持两个数的除法运算。\n\n"
        "##### 2.2 表达式解析\n\n"
        "- **表达式解析**：能够解析并计算复杂的数学表达式，支持括号、优先级等。\n\n"
        "##### 2.3 表达式树可视化\n\n"
        "- **表达式树可视化**：支持将表达式树以图形方式展示，帮助用户理解表达式的结构。\n\n"
        "##### 2.4 变量赋值\n\n"
        "- **变量赋值**：支持为表达式中的变量赋值，方便进行复杂的计算。\n\n"
        "##### 2.5 常量合并\n\n"
        "- **常量合并**：能够自动合并表达式中的常量，简化表达式。\n\n"
        "##### 2.6 求导功能\n\n"
        "- **求导功能**：支持对表达式进行求导操作，计算表达式的导数。\n\n"
        "##### 2.7 三角函数计算\n\n"
        "- **三角函数计算**：支持三角函数的计算，包括正弦、余弦、正切等。\n\n"
        "##### 2.8 撤销与重做\n\n"
        "- **撤销**：支持撤销上一步操作。\n"
        "- **重做**：支持重做上一步撤销的操作。\n\n"
        "##### 2.9 主题切换\n\n"
        "- **主题切换**：支持在浅色和深色主题之间切换，提升用户体验。\n\n"
        "##### 2.10 帮助文档\n\n"
        "- **帮助文档**：提供详细的帮助文档，解释各个功能的使用方法。\n\n"
        "#### 3. 技术栈\n\n"
        "- **编程语言**：C++\n"
        "- **GUI框架**：Qt\n"
        "- **数据结构**：表达式树、栈、队列\n"
        "- **算法**：表达式解析、常量合并、求导算法\n\n"
        "#### 4. 代码结构\n\n"
        "##### 4.1 主要文件\n\n"
        "- **mainwindow.cpp/mainwindow.h**：主窗口类，负责处理计算器的各种功能。\n"
        "- **expression.cpp/expression.h**：表达式类，负责表达式的解析、计算和操作。\n"
        "- **binarytreevisualizer.cpp/binarytreevisualizer.h**：表达式树可视化类，负责将表达式树以图形方式展示。\n"
        "- **help.cpp/help.h**：帮助文档类，负责显示帮助文档。\n\n"
        "##### 4.2 用户界面\n\n"
        "- **mainwindow.ui**：主窗口的用户界面设计。\n"
        "- **help.ui**：帮助文档窗口的用户界面设计。\n\n"
        "#### 5. 使用说明\n\n"
        "##### 5.1 运行程序\n\n"
        "程序已经通过 `windeployqt` 打包好，所有的动态依赖库已经放到 `exe` 所在文件夹，请不要挪动程序 `exe` 所在目录的任何文件，以免发生未知 Bug。\n\n"
        "要运行文件，首先打开 `Calculator/Calculator_V1.0.0` 文件夹，双击运行 `Calculator.exe` 文件。\n\n"
        "##### 5.2 基本计算功能\n\n"
        "- **加法**：输入两个数，点击加号按钮进行加法运算。\n"
        "- **减法**：输入两个数，点击减号按钮进行减法运算。\n"
        "- **乘法**：输入两个数，点击乘号按钮进行乘法运算。\n"
        "- **除法**：输入两个数，点击除号按钮进行除法运算。\n\n"
        "##### 5.3 表达式解析\n\n"
        "- **表达式解析**：在输入框中输入复杂的数学表达式，点击等号按钮进行计算。\n\n"
        "##### 5.4 表达式树可视化\n\n"
        "- **表达式树可视化**：在输入框中输入表达式，点击“Show Tree”按钮，查看表达式树的可视化结果。\n\n"
        "##### 5.5 变量赋值\n\n"
        "- **变量赋值**：点击“Assign”按钮，输入变量名和值，为表达式中的变量赋值。\n\n"
        "##### 5.6 常量合并\n\n"
        "- **常量合并**：点击“Merge Constant”按钮，自动合并表达式中的常量。\n\n"
        "##### 5.7 求导功能\n\n"
        "- **求导功能**：点击“Diff”按钮，输入变量名，对表达式进行求导操作。\n\n"
        "##### 5.8 三角函数计算\n\n"
        "- **三角函数计算**：点击“Tri”按钮，进行三角函数的计算。\n\n"
        "##### 5.9 撤销与重做\n\n"
        "- **撤销**：点击“Undo”按钮，撤销上一步操作。\n"
        "- **重做**：点击“Redo”按钮，重做上一步撤销的操作。\n\n"
        "##### 5.10 主题切换\n\n"
        "- **主题切换**：点击“View”菜单，选择“Light/Dark”，在浅色和深色主题之间切换。\n\n"
        "##### 5.11 帮助文档\n\n"
        "- **帮助文档**：点击“Help”菜单，选择“About”，查看帮助文档。\n\n"
        "#### 6. 开发团队\n\n"
        "- **开发者**：廖浩然\n"
        "- **学号**：23323068\n\n"
        "#### 7. 版本信息\n\n"
        "- **版本号**：1.1.0\n"
        "- **发布日期**：2024年12月3日\n\n"
        "#### 8. 联系方式\n\n"
        "- **邮箱**：liaohr9@mail2.sysu.edu.cn\n"
        );

    QVBoxLayout layout(&helpDialog);
    layout.addWidget(&helpText);
    helpDialog.setLayout(&layout);

    helpDialog.exec();
}
