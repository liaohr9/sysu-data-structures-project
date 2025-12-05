# Project 3 实验报告：基于二叉树的计算器应用

## 个人信息

**学号:** 23323068  
**姓名:** 廖浩然  
**指导老师:** 苏卓教授

## 1. 程序功能说明

本项目实现了一个基于Qt的计算器应用，具备以下功能：

- **基本计算功能**：支持加、减、乘、除、幂等基本运算。
- **表达式解析**：能够解析并计算复杂的数学表达式。
- **表达式树可视化**：支持将表达式树以图形方式展示。
- **变量赋值**：支持为表达式中的变量赋值。
- **常量合并**：能够自动合并表达式中的常量。
- **求导功能**：支持对表达式进行求导操作。
- **撤销与重做**：支持撤销和重做操作。
- **帮助文档**：提供简单的帮助文档。

## 2. 程序运行截图

### 主页面GUI展示

#### 主窗口

<img src="C:\Users\19912\AppData\Roaming\Typora\typora-user-images\image-20241123121239182.png" alt="image-20241123121239182" style="zoom:50%;" />

#### 下拉菜单

<img src="C:\Users\19912\AppData\Roaming\Typora\typora-user-images\image-20241123121349053.png" alt="image-20241123121349053" style="zoom:50%;" />

<img src="C:\Users\19912\AppData\Roaming\Typora\typora-user-images\image-20241123121411118.png" alt="image-20241123121411118" style="zoom:50%;" />

### 输入前缀表达式建立二叉树

<img src="C:\Users\19912\AppData\Roaming\Typora\typora-user-images\image-20241123121505933.png" alt="image-20241123121505933" style="zoom:50%;" />

点击=显示为中缀表达式（再次点击自动合并常量）

<img src="C:\Users\19912\AppData\Roaming\Typora\typora-user-images\image-20241123121529935.png" alt="image-20241123121529935" style="zoom:50%;" />

### 表达式树可视化

点击ShowTree即可可视化二叉树

<img src="C:\Users\19912\AppData\Roaming\Typora\typora-user-images\image-20241123121556608.png" alt="image-20241123121556608" style="zoom:50%;" />



### 变量赋值

点击assign，然后输入即可对特定变量赋值

<img src="C:\Users\19912\AppData\Roaming\Typora\typora-user-images\image-20241123121927770.png" alt="image-20241123121927770" style="zoom:50%;" />

<img src="C:\Users\19912\AppData\Roaming\Typora\typora-user-images\image-20241123121943373.png" alt="image-20241123121943373" style="zoom:50%;" />

<img src="C:\Users\19912\AppData\Roaming\Typora\typora-user-images\image-20241123122042115.png" alt="image-20241123122042115" style="zoom:50%;" />

<img src="C:\Users\19912\AppData\Roaming\Typora\typora-user-images\image-20241123122104884.png" alt="image-20241123122104884" style="zoom:50%;" />

### 常量合并

对上述表达式运算结果，点击Merge Constant之后

<img src="C:\Users\19912\AppData\Roaming\Typora\typora-user-images\image-20241123122218163.png" alt="image-20241123122218163" style="zoom:50%;" />

### 求导功能

点击求导按钮

<img src="C:\Users\19912\AppData\Roaming\Typora\typora-user-images\image-20241123122305529.png" alt="image-20241123122305529" style="zoom:50%;" />

输入z之后点击confirm

<img src="C:\Users\19912\AppData\Roaming\Typora\typora-user-images\image-20241123122332624.png" alt="image-20241123122332624" style="zoom:50%;" />

稍显混乱，我们点击Merge Constant

<img src="C:\Users\19912\AppData\Roaming\Typora\typora-user-images\image-20241123122415975.png" alt="image-20241123122415975" style="zoom:50%;" />

可以看到满足求导的要求

再赋值

<img src="C:\Users\19912\AppData\Roaming\Typora\typora-user-images\image-20241123122507667.png" alt="image-20241123122507667" style="zoom:50%;" />

<img src="C:\Users\19912\AppData\Roaming\Typora\typora-user-images\image-20241123122519527.png" alt="image-20241123122519527" style="zoom:50%;" />

再按一次等号得到结果

<img src="C:\Users\19912\AppData\Roaming\Typora\typora-user-images\image-20241123122536440.png" alt="image-20241123122536440" style="zoom:50%;" />

<img src="C:\Users\19912\AppData\Roaming\Typora\typora-user-images\image-20241123122607732.png" alt="image-20241123122607732" style="zoom:60%;" />

注意：我们这里的求导功能是采用了类似于链式法则的求导方法，即对于每个节点，我们都会对其左右子树进行求导，然后根据不同的运算符类型进行相应的求导操作。所以理论上可以对任意复杂的表达式进行求导

当然由于时间紧迫，我没有全面地测试所有的情况，所以可能会有一些未知的bug

### 撤销与重做

我们刚刚做了这么多操作如果不想做了，可以点击撤销，也可以按快捷键Ctrl+Z

<img src="C:\Users\19912\AppData\Roaming\Typora\typora-user-images\image-20241123122741401.png" alt="image-20241123122741401" style="zoom:50%;" />

可以一步步回到最开始

<img src="C:\Users\19912\AppData\Roaming\Typora\typora-user-images\image-20241123121943373.png" alt="image-20241123121943373" style="zoom:50%;" />

当然，如果你想要回到最后一步，可以点击重做，或者按快捷键Ctrl+Y

### 帮助文档

非常的用户友好~~

<img src="C:\Users\19912\Desktop\Project 3 实验报告：基于二叉树的计算器应用.assets\image-20241123143526413.png" alt="image-20241123143526413" style="zoom:50%;" />

<img src="C:\Users\19912\Desktop\Project 3 实验报告：基于二叉树的计算器应用.assets\image-20241123143541395.png" alt="image-20241123143541395" style="zoom:55%;" />

## 3. 部分关键代码说明

### 1. Expression类

#### 1.1 构造函数和表达式树构建

```cpp
Expression::Expression(QString prefix) {
    this->prefix = prefix;
    try {
        this->expressionTree = buildTree(prefix);
        history.push(prefix);
    } catch (const char* msg) {
        cout << msg << endl;
    }
}
```

- 构造函数接受一个前缀表达式字符串，并通过`buildTree`函数构建表达式树。
- 如果构建过程中出现错误，捕获异常并输出错误信息。

#### 1.2 构建表达式树

```cpp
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
```

- 通过栈来解析前缀表达式并构建二叉树。
- 从右到左遍历前缀表达式，操作数入栈，操作符出栈两个操作数并构建新节点，再将新节点入栈。

#### 1.3 转换为前序和中序表达式

```cpp
QString Expression::recur2prefix(TreeNode* tree) {
    if (!tree) {
        return "";
    }

    if (!tree->left && !tree->right) {
        return tree->val;
    }

    QString left = recur2prefix(tree->left);
    QString right = recur2prefix(tree->right);

    return tree->val + left + right;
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

    return "(" + left + tree->val + right + ")";
}
```

- `recur2prefix` 和 `recur2infix` 分别通过递归遍历树来生成前序和中序表达式。
- 前序遍历根-左-右，中序遍历左-根-右，并在必要时添加括号。

#### 1.4 合并常数

```cpp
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
                if (handleSpecialCases(node)) {
                    stk.push(node);
                    continue;
                }
            }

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
}
```

- 使用栈遍历树，找到可以合并的常数节点。
- 如果左右子树都是常数且不包含变量，则计算结果并替换当前节点。

#### 1.5 求导

```cpp
void Expression::partial(TreeNode* root, QString var) {
    stack<TreeNode*> stk;
    stk.push(root);

    while (!stk.empty()) {
        TreeNode* node = stk.top();
        stk.pop();

        if (!node) {
            continue;
        }

        if (node->val == var) {
            node->val = "1";
        } else if (!node->left && !node->right) {
            node->val = "0";
        } else {
            if (node->val == "+") {
                stk.push(node->left);
                stk.push(node->right);
            } else if (node->val == "-") {
                stk.push(node->left);
                stk.push(node->right);
            } else if (node->val == "*") {
                // 处理乘法求导
                // ...
            } else if (node->val == "/") {
                // 处理除法求导
                // ...
            } else if (node->val == "^") {
                // 处理幂函数求导
                // ...
            }
        }
    }
}
```

- 使用栈遍历树，根据节点的操作符进行相应的导数计算。
- 不同的操作符有不同的求导规则，例如加法、乘法、除法、幂函数等。

#### 1.6 计算结果

```cpp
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
```

- 递归计算表达式树的值。
- 根据操作符的不同，进行相应的算术运算。

### 2. GUI部分

#### 2.1 主窗口类接口

```cpp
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

private:
    Ui::MainWindow *ui;
    Expression* exp;
    BinaryTreeVisualizer visualizer;
};
```

- 主窗口类提供了各种按钮点击事件的槽函数。
- 包含表达式计算、结果显示、变量赋值、常数合并、求导等功能的接口。

#### 2.2 表达式树可视化类接口

```cpp
class BinaryTreeVisualizer : public QGraphicsView {
    Q_OBJECT

public:
    BinaryTreeVisualizer(TreeNode* root = nullptr, QWidget* parent = nullptr);
    void draw();
    void setTree(TreeNode* rt);

private:
    void drawNode(TreeNode* node, const QPointF& position);
    void drawEdge(const QPointF& from, const QPointF& to);

    TreeNode* root;
    QGraphicsScene* scene;
};
```

- 提供绘制表达式树图形表示的接口。
- `draw` 函数负责绘制整个树，`setTree` 用于设置要绘制的树的根节点。

### 3. BinaryTreeVisualizer类

#### 3.1 绘制树的接口

```cpp
void BinaryTreeVisualizer::draw() {
    if (!root) return;

    scene->clear();

    QQueue<TreeNode*> nodeQueue;
    QQueue<QPointF> positionQueue;

    nodeQueue.enqueue(root);
    positionQueue.enqueue(QPointF(0, 0));

    int level = 0;
    int nodesInCurrentLevel = 1;
    int nodesInNextLevel = 0;

    while (!nodeQueue.isEmpty()) {
        TreeNode* currentNode = nodeQueue.dequeue();
        QPointF currentPosition = positionQueue.dequeue();

        drawNode(currentNode, currentPosition);

        if (currentNode->left) {
            nodeQueue.enqueue(currentNode->left);
            QPointF leftChildPosition(currentPosition.x() - 100 / (level + 1), currentPosition.y() + 100);
            positionQueue.enqueue(leftChildPosition);
            drawEdge(currentPosition, leftChildPosition);
            nodesInNextLevel++;
        }

        if (currentNode->right) {
            nodeQueue.enqueue(currentNode->right);
            QPointF rightChildPosition(currentPosition.x() + 100 / (level + 1), currentPosition.y() + 100);
            positionQueue.enqueue(rightChildPosition);
            drawEdge(currentPosition, rightChildPosition);
            nodesInNextLevel++;
        }

        nodesInCurrentLevel--;
        if (nodesInCurrentLevel == 0) {
            level++;
            nodesInCurrentLevel = nodesInNextLevel;
            nodesInNextLevel = 0;
        }
    }
}
```

- 使用广度优先搜索（BFS）遍历树，并在图形场景中绘制节点和边。
- `drawNode` 和 `drawEdge` 分别负责绘制节点和边的具体实现。

## 4. 程序运行方式简要说明

程序已经通过 `windeployqt` 打包好，所有的动态依赖库已经放到 `exe` 所在文件夹，请不要挪动程序 `exe` 所在目录的任何文件，以免发生未知 Bug。

要运行文件，首先打开 `CalTree` 文件夹，双击运行 `Cal_Tree.exe` 文件。

## 5. 心得和收获

1. **树在表达式中的应用**：
   - 通过将数学表达式表示为树结构，我理解了如何用树来表示运算符和操作数的关系。这种表示方法清晰地展示了运算的优先级和顺序，这一种表达方式可以简化对表达式的处理，转化为树的操作
   - 在`Expression`类中，通过前缀表达式构建树的过程让我认识到树在解析和评估表达式中的重要性
2. **前缀和中缀表示**：
   - 通过递归将树转换为前缀和中缀表示，我巩固了二叉树的遍历方法，如前序遍历和中序遍历，这让我对树的遍历有了更深入的理解
3. **求导操作**：
   - 实现`partial`函数计算导数的过程让我挑战了不同操作符的求导规则，并通过创建新节点来表示导数表达式，这让我理解了如何程序化地处理复杂表达式。我之前学习过CS231n的课程，里头对于一个神经网络层的求导也是类似的思路，用计算图来表示，只要完成了每一个节点的前向和反向求导操作，就可以构成一整张计算图，所以这里的求导操作也是一个很好的实践
4. **GUI编程**：
   - 在GUI部分，我深化了如何使用Qt的信号和槽机制连接前端和后端逻辑，这让我对事件驱动编程有了初步认识。
5. **C++编程技巧**：
   1. 动态内存，可恶的动态内存管理，爆了好多次内存泄漏，还有一些未知的bug，这个是我需要继续加强的地方
   2. 项目中对内存管理的实践，特别是在树的管理中使用指针，仍较为生疏，需要进一步加强
   3. 好在通过异常处理，我能够优雅地处理错误，预防程序崩溃

## 6. 不足与反思

尽管程序实现了基本的功能，但由于时间的限制，仍存在一些不足之处：

- **界面设计**：界面设计较为简单，缺乏美观性。
- **功能扩展**：部分功能由于时间原因尚未完全实现。
- **性能优化**：对于复杂表达式的处理性能有待优化。
- **错误处理**：缺乏完善的错误处理机制，可能导致程序在某些情况下崩溃。

在未来的开发中，我将继续完善这些功能，并进一步优化程序的性能和用户体验。

## 7. 参考内容

- [Qt 官方文档](https://doc.qt.io/)

## 8. 联系方式

- **邮箱:** liaohr9@mail2.sysu.edu.cn

## 9. 版本信息

- **版本号:** 1.2.0
- **发布日期:** 2024年11月26日