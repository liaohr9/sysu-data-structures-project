#ifndef EXPRESSION_H
#define EXPRESSION_H

#define EDIT 0
#define RESULT 1
#define REDOUNDO 2
#define ERROR 3

#include <QString>
#include <stack>
#include <memory>
#include <QDialog>
#include <QLabel>

using namespace std;

struct TreeNode {
    QString val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(QString x, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};

class Expression {
public:
    QString prefix;
    QString infix;
    TreeNode* expressionTree = nullptr;
    stack<QString> history;
    stack<QString> undoContainer;

    int status = EDIT;

public:
    Expression(QString prefix);
    Expression() = default;
    void setExp(QString prefix);
    ~Expression();

    // 实现以下方法
    QString toInfix();   // 转化为中缀表达式
    QString toPrefix();
    QString getInfix();  // 获取中缀表达式
    void assign(QString var, int value);
    QString calculate();
    void operator+=(const Expression& rhs);
    void MergeConstant();
//    bool isPrefix();

    static void partial(TreeNode* root, QString var);
    static TreeNode* buildTree(QString prefix);
    static void freeTree(TreeNode* expressionTree);
    static bool isOperator(QChar token);
    static bool isConstant(TreeNode* node);
    static QString recur2infix(TreeNode* tree);
    static QString recur2prefix(TreeNode* tree);
    static int evaluate(TreeNode* node);
    static bool containsVariable(TreeNode* node);
    static bool isVariable(TreeNode* node);
    static TreeNode* cloneTree(TreeNode* node);
    static bool haveVar(TreeNode* node, QString var);

    bool handleSpecialCases(TreeNode* node);
};

#endif // EXPRESSION_H
