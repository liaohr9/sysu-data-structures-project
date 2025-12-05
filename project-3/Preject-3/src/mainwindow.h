#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "expression.h"
#include "binarytreevisualizer.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onNumberButtonClicked(const QString &number);
    void onOperatorButtonClicked(const QString &operatorSymbol);
    void onEqualButtonClicked();
    void onClearButtonClicked();
    void onPrefixButtonClicked();
    void onInfixButtonClicked();
    void onAssignButtonClicked();
    void onMergeConstantButtonClicked();
    void onDiffButtonClicked();
    void onTriButtonClicked();
    void onActionCloseTriggered();
    void onActionRefreshTriggered();
    void onActionUndoTriggered();
    void onActionRedoTriggered();
    void onHelpClicked();
    void onTextChanged();

    void Exception(const char* msg);
    void showTree();
    // todo


private:
    Ui::MainWindow *ui;
    Expression* exp;
//    int status = NORMAL;
    BinaryTreeVisualizer visualizer;

};

#endif // MAINWINDOW_H
