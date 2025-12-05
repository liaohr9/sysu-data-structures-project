#include "Expression.h"
#include <cmath>
#include <iostream>

using namespace std;

Expression::Expression(QString prefix) {
    this->prefix = prefix;
    try {
        this->expressionTree = buildTree(prefix);
        history.push(prefix);
    } catch (const char* msg) {
        cout << msg << endl;
    }
}

void Expression::setExp(QString prefix) {
    this->prefix = prefix;

    this->expressionTree = buildTree(prefix);
    if (status != REDOUNDO)
        history.push(prefix);

}

Expression::~Expression() {
    freeTree(this->expressionTree);
}

void Expression::operator+=(const Expression& rhs) {
    this->expressionTree = new TreeNode("+", this->expressionTree, rhs.expressionTree);
}

bool Expression::handleSpecialCases(TreeNode* node) {
    if (node->val == "+") {
        if (node->left->val == "0" && node->right->val == "0") {
            node->val = "0";
            freeTree(node->left);
            node->left = nullptr;
            freeTree(node->right);
            node->right = nullptr;
            return true;
        } else if (node->left->val == "0") {
            node->val = node->right->val;
            freeTree(node->left);
            node->left = node->right->left;
            node->right = node->right->right;
            return true;
        } else if (node->right->val == "0") {
            node->val = node->left->val;
            freeTree(node->right);
            node->right = node->left->right;
            node->left = node->left->left;
            return true;
        }
    } else if (node->val == "*") {
        if (node->left->val == "0" || node->right->val == "0") {
            node->val = "0";
            freeTree(node->left);
            node->left = nullptr;
            freeTree(node->right);
            node->right = nullptr;
            return true;
        } else if (node->left->val == "1") {
            node->val = node->right->val;
            freeTree(node->left);
            node->left = node->right->left;
            node->right = node->right->right;
            return true;
        } else if (node->right->val == "1") {
            node->val = node->left->val;
            freeTree(node->right);
            node->right = node->left->right;
            node->left = node->left->left;
            return true;
        }
    } else if (node->val == "-") {
        if (node->left->val == "0" && node->right->val == "0") {
            node->val = "0";
            freeTree(node->left);
            node->left = nullptr;
            freeTree(node->right);
            node->right = nullptr;
            return true;
        } else if (node->left->val == "0") {
            return false;
        } else if (node->right->val == "0") {
            node->val = node->left->val;
            freeTree(node->right);
            node->right = node->left->right;
            node->left = node->left->left;
            return true;
        }
    } else if (node->val == "/") {
        if (node->left->val == "0") {
            node->val = "0";
            freeTree(node->left);
            node->left = nullptr;
            freeTree(node->right);
            node->right = nullptr;
            return true;
        } else if (node->right->val == "1") {
            node->val = node->left->val;
            freeTree(node->right);
            node->right = node->left->right;
            node->left = node->left->left;
            return true;
        }
    } else if (node->val == "^") {
        if (node->left && node->left->val == "^") {
            TreeNode* tmp = node->left;
            TreeNode* lr = tmp->right;
            node->left = tmp->left;
            node->right = new TreeNode("*", lr, node->right);
            delete tmp;
        }

        if (node->right->val == "0") {
            node->val = "1";
            freeTree(node->right);
            node->right = nullptr;
            freeTree(node->left);
            node->left = nullptr;
            return true;
        } else if (node->right->val == "1") {
            node->val = node->left->val;
            freeTree(node->right);
            node->right = nullptr;
            freeTree(node->left);
            node->left = nullptr;
            return true;
        }
    }

    return false;
}

void Expression::MergeConstant() {
        stack<TreeNode*> stk;
        stk.push(this->expressionTree);

        while (!stk.empty()) {
            TreeNode* node = stk.top();
            stk.pop();

            if (!node) {
                continue;
            }

            if (node->left && node->right) {
                if (isOperator(node->val[0])) {
                    // 检查是否满足特殊合并条件
                    if (handleSpecialCases(node)) {
                        stk.push(node);
                        continue;  // 已经处理，跳过常规合并
                    }
                }

                // 检查左右子树是否都是常数
                if (!containsVariable(node->left) && !containsVariable(node->right)) {
                    int leftVal = evaluate(node->left);
                    int rightVal = evaluate(node->right);
                    int result;

                    if (node->val == "+")
                        result = leftVal + rightVal;
                    else if (node->val == "-")
                        result = leftVal - rightVal;
                    else if (node->val == "*")
                        result = leftVal * rightVal;
                    else if (node->val == "/") {
                        if (rightVal == 0) {
                            throw "Divide by zero.";
                        }
                        result = leftVal / rightVal;
                    } else if (node->val == "^") {
                        result = pow(leftVal, rightVal);
                    } else
                        continue;
                    node->val = QString::number(result);
                    freeTree(node->left);
                    freeTree(node->right);
                    node->left = node->right = nullptr;
                } else {
                    stk.push(node->left);
                    stk.push(node->right);
                }
            }
        }
        if (!history.empty() && history.top() == toPrefix()) {
            return;
        } else {
            history.push(toPrefix());
            MergeConstant();
        }
}

TreeNode* Expression::cloneTree(TreeNode* node) {
    if (!node)
        return nullptr;
    TreeNode* newNode = new TreeNode(node->val);
    newNode->left = cloneTree(node->left);
    newNode->right = cloneTree(node->right);
    return newNode;
}

bool Expression::haveVar(TreeNode* node, QString var) {
    if (!node)
        return false;
    if (node->val == var)
        return true;
    return haveVar(node->left, var) || haveVar(node->right, var);
}

void Expression::partial(TreeNode* root, QString var) {
    std::stack<TreeNode*> stk;
    stk.push(root);

    while (!stk.empty()) {
        TreeNode* node = stk.top();
        stk.pop();

        if (!node) {
            continue;
        }

        if (node->val == var) {
            // 如果当前节点是变量，求导结果为1
            node->val = "1";
        } else if (!node->left && !node->right) {
            // 如果当前节点是常数或非目标变量，求导结果为0
            node->val = "0";
        } else {
            // 处理运算符节点
            if (node->val == "+") {
                // 加法求导：(f + g)' = f' + g'
                stk.push(node->left);
                stk.push(node->right);
            } else if (node->val == "-") {
                // 减法求导：(f - g)' = f' - g'
                stk.push(node->left);
                stk.push(node->right);
            } else if (node->val == "*") {
                // 乘法求导：(f * g)' = f' * g + f * g'
                TreeNode* f = node->left;
                TreeNode* g = node->right;

                // 备份原始子树
                TreeNode* f_copy = cloneTree(f);
                TreeNode* g_copy = cloneTree(g);

                // 构建新的子树
                node->val = "+";
                node->left = new TreeNode("*", f_copy, g);
                node->right = new TreeNode("*", f, g_copy);

                // 压栈以继续求导
                stk.push(node->left->left);    // f'
                stk.push(node->right->right);  // g'
            } else if (node->val == "/") {
                // 除法求导：(f / g)' = (f' * g - f * g') / (g^2)
                TreeNode* f = node->left;
                TreeNode* g = node->right;

                // 备份子树
                TreeNode* f_prime = cloneTree(f);
                TreeNode* g_clone1 = cloneTree(g);
                TreeNode* g_clone2 = cloneTree(g);
                TreeNode* f_clone = cloneTree(f);
                TreeNode* g_prime = cloneTree(g);

                // 求导 f' 和 g'
                if (haveVar(f, var)) {
                    partial(f_prime, var);
                } else {
                    f_prime->val = "0";
                    freeTree(f_prime->left);
                    freeTree(f_prime->right);
                }
                if (haveVar(g, var)) {
                    partial(g_prime, var);
                } else {
                    node->left = f_prime;
                    continue;
                }


                // 构建分子：(f' * g) - (f * g')
                TreeNode* numerator_left = new TreeNode("*", cloneTree(f_prime), cloneTree(g_clone1));
                TreeNode* numerator_right = new TreeNode("*", cloneTree(f_clone), cloneTree(g_prime));
                TreeNode* numerator = new TreeNode("-", numerator_left, numerator_right);

                // 构建分母：(g^2)
                TreeNode* denominator = new TreeNode("^", cloneTree(g_clone2), new TreeNode("2"));

                // 更新当前节点
                node->val = "/";
                node->left = numerator;
                node->right = denominator;
            } else if (node->val == "^") {
                // 幂函数求导：(x^n)' = n * x^(n-1)
                TreeNode* left = node->left;
                TreeNode* right = node->right;
                if (left->val == var) {
                    // 如果底数是变量x
                    int exponent = right->val.toInt();
                    node->val = "*";
                    node->left = new TreeNode(QString::number(exponent));
                    node->right = new TreeNode("^", left, new TreeNode(QString::number(exponent - 1)));
                    // stk.push(node->right->left);
                    // stk.push(node->right->right);
                } else {
                    // 如果底数不是变量x，求导结果为0
                    node->val = "0";
                }
            }
        }
    }
}

TreeNode* Expression::buildTree(QString prefix) {
    if (prefix.isEmpty()) {
        return nullptr;
    }

    stack<TreeNode*> oprs;
    int n = prefix.size();
    for (int i = n - 1; i >= 0; i--) {
        if (isOperator(prefix.at(i))) {
            if (oprs.empty()) {
                throw "Invalid prefix expression.";
            }
            TreeNode* left = oprs.top();
            oprs.pop();
            if (oprs.empty()) {
                throw "Invalid prefix expression.";
            }
            TreeNode* right = oprs.top();
            oprs.pop();
            oprs.push(new TreeNode(QString(1, prefix.at(i)), left, right));
        } else {
            oprs.push(new TreeNode(QString(1, prefix.at(i))));
        }
    }

    return oprs.top();
}

void Expression::freeTree(TreeNode* tree) {
    if (tree) {
        freeTree(tree->left);
        freeTree(tree->right);
        delete tree;
    }
}

bool Expression::isOperator(QChar token) {
    return token == '+' || token == '-' || token == '*' || token == '/' || token == '^';
}

bool Expression::isConstant(TreeNode* node) {
    if (!node)
        return false;
    for (QChar c : node->val) {
        if (!c.isDigit())
            return false;
    }
    return true;
}

bool Expression::isVariable(TreeNode* node) {
    return !isOperator(node->val.at(0)) && node->left == nullptr && node->right == nullptr;
}

QString Expression::recur2infix(TreeNode* tree) {
    if (!tree) {
        return "";
    }

    if (!tree->left && !tree->right) {
        return tree->val;
    }

    QString left = recur2infix(tree->left);
    QString right = recur2infix(tree->right);

    if (left == "0" && tree->val == "*" || right == "0" && tree->val == "*") {
        return "0";
    } else if (left == "0" && tree->val == "-") {
        return "-" + right;
    } else {
        return "(" + left + tree->val + right + ")";
    }
}

QString Expression::recur2prefix(TreeNode *tree) {
    if (!tree) {
        return "";
    }

    if (!tree->left && !tree->right) {
        return tree->val;
    }

    QString left = recur2prefix(tree->left);
    QString right = recur2prefix(tree->right);

    if (left == "0" && tree->val == "*" || right == "0" && tree->val == "*") {
        return "0";
    } else if (left == "0" && tree->val == "-") {
        return "-" + right;
    } else {
        return tree->val + left + right;
    }
}

QString Expression::toInfix() {
    return recur2infix(this->expressionTree);
}

QString Expression::toPrefix() {
    return recur2prefix(this->expressionTree);
}

QString Expression::getInfix() {
    return toInfix();
}

void Expression::assign(QString var, int value) {
    cout << "Assign " << var.toStdString() << " = " << value << endl;
    // 遍历表达式树，将变量替换为值
    stack<TreeNode*> stk;
    stk.push(this->expressionTree);

    while (!stk.empty()) {
        TreeNode* node = stk.top();
        stk.pop();

        if (!node) {
            continue;
        }

        if (!node->left && !node->right) {
            if (node->val == var) {
                node->val = QString::number(value);
            }
        } else {
            stk.push(node->left);
            stk.push(node->right);
        }
    }
}

int Expression::evaluate(TreeNode* node) {
    if (!node->left && !node->right) {
        return node->val.toInt();
    }

    int leftVal = evaluate(node->left);
    int rightVal = evaluate(node->right);

    if (node->val == "+")
        return leftVal + rightVal;
    if (node->val == "-")
        return leftVal - rightVal;
    if (node->val == "*")
        return leftVal * rightVal;
    if (node->val == "/") {
        if (rightVal == 0) {
            throw "Divide by zero.";
        }
        return leftVal / rightVal;
    }
    if (node->val == "^")
        return pow(leftVal, rightVal);

    return 0;
}

bool Expression::containsVariable(TreeNode* node) {
    if (!node)
        return false;
    if (!node->left && !node->right) {
        return !node->val.at(0).isDigit();
    }
    return containsVariable(node->left) || containsVariable(node->right);
}

QString Expression::calculate() {
    try {
        if (containsVariable(this->expressionTree)) {
            throw "Expression contains variables.";
        }
        return QString::number(evaluate(this->expressionTree));
    } catch (const char* msg) {
        cout << msg << endl;
        return msg;
    }
}

