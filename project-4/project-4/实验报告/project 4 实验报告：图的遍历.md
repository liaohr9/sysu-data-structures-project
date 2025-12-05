# Project 4 实验报告：图的遍历

## 个人信息

**学号:** 23323068  
**姓名:** 廖浩然  
**指导老师:** 苏卓教授

## 1. 程序功能说明

本项目实现了一个基于图的遍历应用，具备以下功能：

- **深度优先搜索（DFS）**：基于邻接多重表和邻接表的深度优先遍历，支持递归和非递归实现。
- **广度优先搜索（BFS）**：基于邻接多重表和邻接表的广度优先遍历，支持非递归实现。
- **生成树构建**：基于深度优先搜索和广度优先搜索生成树，并以树形结构输出。
- **最短路径计算**：使用 Dijkstra 算法计算指定起点到其他顶点的最短路径及其路径长度。
- **路径的展示**：计算出最短路径的同时还可以将路径上所有节点显示出来
- **图的加载与可视化**：支持从文件加载图数据，并提供图的调试输出功能。

## 2. 程序运行截图

### 主页面GUI展示

#### 主窗口

<img src="E:\0Code\QtApp\12306\廖浩然 23323068 project-4\实验报告\project 4 实验报告：图的遍历.assets\image-20241217211650483.png" alt="image-20241217211650483" style="zoom:67%;" />

### 深度优先搜索与广度优先搜索

这一部分不好用gui展示，所以我在代码中写了一个调试函数，用于调试深度优先搜索和广度优先搜索，下面是调试函数的代码

```C++	
int main() {
    freopen("debugin", "r", stdin);
    Graph g;
    cout << "load Graph\n";
    g.DebugLoadGraph();
    cout << "Done\n";

    cout << "-----------------" << endl;
    cout << "Print Adj Mul Table\n";
    g.DebugPrintGraph();
    cout << "-----------------" << endl;
    g.DebugPrintAdjList();

    cout << "-----------------" << endl;
    DebugMulDfsBfs(g);

    cout << "-----------------" << endl;
    DebugAdjDfsBfs(g);
    return 0;
}
```

输出如下所示

```shell
load Graph
Done
-----------------
Print Adj Mul Table
哈尔滨-->(长春, 哈尔滨, 242) -> 
长春-->(沈阳, 长春, 305) -> (长春, 哈尔滨, 242) ->
沈阳-->(天津, 沈阳, 704) -> (大连, 沈阳, 397) -> (沈阳, 长春, 305) ->
大连-->(大连, 沈阳, 397) ->
天津-->(北京, 天津, 137) -> (天津, 徐州, 674) -> (天津, 沈阳, 704) ->
北京-->(呼和浩特, 北京, 668) -> (北京, 郑州, 695) -> (北京, 天津, 137) ->
呼和浩特-->(兰州, 呼和浩特, 1145) -> (西宁, 兰州, 216) ->
兰州-->(乌鲁木齐, 兰州, 1892) -> (兰州, 呼和浩特, 1145) -> (兰州, 西安, 676) ->
乌鲁木齐-->(乌鲁木齐, 兰州, 1892) ->
西宁-->(西宁, 兰州, 216) ->
西安-->(兰州, 西安, 676) -> (西安, 郑州, 511) -> (西安, 成都, 842) ->
郑州-->(北京, 郑州, 695) -> (西安, 郑州, 511) -> (郑州, 徐州, 349) -> (郑州, 武汉, 534) ->
徐州-->(天津, 徐州, 674) -> (郑州, 徐州, 349) -> (徐州, 上海, 651) ->
上海-->(徐州, 上海, 651) -> (上海, 南昌, 825) -> 
武汉-->(郑州, 武汉, 534) -> (武汉, 株洲, 409) ->
成都-->(西安, 成都, 842) -> (成都, 昆明, 1100) -> (成都, 贵阳, 967) ->
昆明-->(成都, 昆明, 1100) -> (昆明, 贵阳, 639) ->
贵阳-->(成都, 贵阳, 967) -> (昆明, 贵阳, 639) -> (贵阳, 株洲, 902) -> (贵阳, 柳州, 607) ->
株洲-->(武汉, 株洲, 409) -> (贵阳, 株洲, 902) -> (株洲, 南昌, 367) -> (株洲, 柳州, 672) -> (株洲, 广州, 675) -> 
南昌-->(上海, 南昌, 825) -> (株洲, 南昌, 367) -> (南昌, 福州, 622) ->
福州-->(南昌, 福州, 622) ->
广州-->(株洲, 广州, 675) -> (广州, 深圳, 140) ->
深圳-->(广州, 深圳, 140) ->
柳州-->(贵阳, 柳州, 607) -> (株洲, 柳州, 672) -> (柳州, 南宁, 255) ->
南宁-->(柳州, 南宁, 255) ->
-----------------
Print Adj Table
哈尔滨-->(长春, 242) -> 
长春-->(沈阳, 305) -> (哈尔滨, 242) ->
沈阳-->(天津, 704) -> (大连, 397) -> (长春, 305) ->
大连-->(沈阳, 397) ->
天津-->(北京, 137) -> (徐州, 674) -> (沈阳, 704) ->
北京-->(呼和浩特, 668) -> (郑州, 695) -> (天津, 137) ->
呼和浩特-->(兰州, 1145) -> (北京, 668) ->
兰州-->(乌鲁木齐, 1892) -> (呼和浩特, 1145) -> (西宁, 216) -> (西安, 676) ->
乌鲁木齐-->(兰州, 1892) ->
西宁-->(兰州, 216) ->
西安-->(兰州, 676) -> (郑州, 511) -> (成都, 842) ->
郑州-->(北京, 695) -> (西安, 511) -> (徐州, 349) -> (武汉, 534) ->
徐州-->(天津, 674) -> (郑州, 349) -> (上海, 651) ->
上海-->(徐州, 651) -> (南昌, 825) ->
武汉-->(郑州, 534) -> (株洲, 409) ->
成都-->(西安, 842) -> (昆明, 1100) -> (贵阳, 967) -> 
昆明-->(成都, 1100) -> (贵阳, 639) ->
贵阳-->(成都, 967) -> (昆明, 639) -> (株洲, 902) -> (柳州, 607) ->
株洲-->(武汉, 409) -> (贵阳, 902) -> (南昌, 367) -> (柳州, 672) -> (广州, 675) ->
南昌-->(上海, 825) -> (株洲, 367) -> (福州, 622) ->
福州-->(南昌, 622) ->
广州-->(株洲, 675) -> (深圳, 140) ->
深圳-->(广州, 140) ->
柳州-->(贵阳, 607) -> (株洲, 672) -> (南宁, 255) ->
南宁-->(柳州, 255) ->
-----------------
Mul-Dfs
哈尔滨 长春 沈阳 大连 天津 徐州 上海 南昌 福州 株洲 广州 深圳 柳州 南宁 贵阳 昆明 成都 西安 兰州 呼和浩特 西宁 乌鲁木齐 武汉 郑州 北京
----------------
Mul-Bfs
哈尔滨 长春 沈阳 天津 大连 北京 徐州 呼和浩特 郑州 上海 兰州 西宁 西安 武汉 南昌 乌鲁木齐 成都 株洲 福州 昆明 贵阳 柳州 广州 南宁 深圳
-----------------
Adj-Dfs
0 1 2 4 5 12 11 13 19 18 14 17 15 10 7 8 6 9 16 23 24 21 22 20 3
----------------
Adj-Bfs
0 1 2 4 5 6 7 8 9 11 10 15 16 17 14 18 23 24 21 22 12 13 19 20 3
```

### 最短路径计算以及路径显示

可以通过滑动来选择不同的起点和终点，然后点击 `Continue` 按钮，程序会计算出最短路径和其路径，并且在界面上显示出来

例如：此时选中了哈尔滨和长春

<img src="E:\0Code\QtApp\12306\廖浩然 23323068 project-4\实验报告\project 4 实验报告：图的遍历.assets\image-20241217212010751.png" alt="image-20241217212010751" style="zoom:67%;" />

点击continue按钮后，程序会计算出哈尔滨到长春的最短路径

<img src="E:\0Code\QtApp\12306\廖浩然 23323068 project-4\实验报告\project 4 实验报告：图的遍历.assets\image-20241220210408958.png" alt="image-20241220210408958" style="zoom:67%;" />

再例如选中乌鲁木齐和深圳

<img src="E:\0Code\QtApp\12306\廖浩然 23323068 project-4\实验报告\project 4 实验报告：图的遍历.assets\image-20241220210434001.png" alt="image-20241220210434001" style="zoom:67%;" />

此外，本程序的图的端点并不是写死的，可以通过修改 `input` 文件来修改图的端点

## 3. 部分关键代码说明

### 1. Graph类

总览

```cpp

// 图类
class Graph {
public:
    unordered_map<string, int> map_s_i;  // 字符串到整数的映射表
    vector<string> map_i_s;              // 整数到字符串的映射表

    vector<Vertex*> adjMulList;              // 邻接多重表
    vector<vector<pair<int, int>>> adjList;  // 邻接表

    int NumOfVer = 0, NumOfEdge = 0;  // 顶点数和边数

public:
    Graph() = default;
    ~Graph();

    void LoadGraph(const char* filename);  // 从文件加载图
    void DebugLoadGraph();                 // 从标准输入加载图，用于调试
    void DebugPrintGraph();                // 打印邻接多重表
    void DebugPrintAdjList();              // 打印邻接表

    void adjMulListAddEdge(int a, int b, int dist);  // 向邻接多重表添加边
    void adjListAddEdge(int a, int b, int dist);     // 向邻接表添加边

    string dfs_mul_stack(int start);  // 使用栈的深度优先搜索（邻接多重表）
    string bfs_mul_stack(int start);  // 使用栈的广度优先搜索（邻接多重表）

    TreeNode* dfs_adj_stack(int start);  // 使用栈的深度优先搜索（邻接表）
    TreeNode* bfs_adj_stack(int start);  // 使用栈的广度优先搜索（邻接表）

    void dijkstra_for(int start, int dest);  // 使用for循环的Dijkstra算法
    void dijkstra_pq(int start, int dest);   // 使用优先队列的Dijkstra算法
};
```

#### 1.1 图的加载与存储

```cpp
void Graph::LoadGraph(const char* filename) {
    ifstream fin(filename);
    if (!fin) {
        cout << "Error: cannot open file " << filename << endl;
        return;
    }
    fin >> NumOfVer >> NumOfEdge;
    for (int i = 0; i < NumOfVer; i++) {
        string name;
        fin >> name;
        map_s_i[name] = i;
        map_i_s.push_back(name);
    }

    for (int i = 0; i < NumOfEdge; i++) {
        int a, b, dist;
        fin >> a >> b >> dist;
        adjMulListAddEdge(a, b, dist);
    }
}
```

- **功能**：从文件加载图数据，初始化顶点和边的信息。
- **实现**：使用 `ifstream` 读取文件内容，将顶点和边的信息存储到邻接多重表中。

#### 1.2 邻接多重表的深度优先搜索和广度优先搜索（DFS&BFS）

```cpp
string Graph::dfs_mul_stack(int start) {
    string result;
    stack<int> s;
    vector<bool> visited(NumOfVer, false);
    s.push(start);
    visited[start] = true;

    while (!s.empty()) {
        int cur = s.top();
        s.pop();
        result += map_i_s[cur] + " ";

        for (auto e = adjMulList[cur]->firstEdge; e != nullptr; e = (cur == e->i) ? e->ilink : e->jlink) {
            if (!visited[e->j]) {
                s.push(e->j);
                visited[e->j] = true;
            }
            if (!visited[e->i]) {
                s.push(e->i);
                visited[e->i] = true;
            }
        }
    }

    return result;
}


// 使用栈的广度优先搜索（邻接多重表）
string Graph::bfs_mul_stack(int start) {
    string result;
    queue<int> q;
    vector<bool> visited(NumOfVer, false);
    q.push(start);
    visited[start] = true;

    while (!q.empty()) {
        int cur = q.front();
        q.pop();
        result += map_i_s[cur] + " ";

        for (auto e = adjMulList[cur]->firstEdge; e != nullptr; e = (cur == e->i) ? e->ilink : e->jlink) {
            if (!visited[e->j]) {
                q.push(e->j);
                visited[e->j] = true;
            }
            if (!visited[e->i]) {
                q.push(e->i);
                visited[e->i] = true;
            }
        }
    }

    return result;
}
```

- **功能**：基于邻接多重表的深度优先搜索和广度优先搜索，并且使用栈实现非递归遍历。
- **实现**：通过栈来存储待访问的节点，遍历过程中标记已访问的节点，避免重复访问。

#### 1.3 邻接表的深度优先搜索和广度优先搜索（DFS&BFS）

```cpp

// 使用栈的深度优先搜索（邻接表）
TreeNode* Graph::dfs_adj_stack(int start) {
    TreeNode* root = new TreeNode(start);
    stack<TreeNode*> s;
    s.push(root);
    vector<bool> visited(NumOfVer, false);
    visited[start] = true;

    while (!s.empty()) {
        TreeNode* cur = s.top();
        s.pop();
        for (auto&& i : adjList[cur->data]) {
            if (!visited[i.first]) {
                TreeNode* child = new TreeNode(i.first);
                cur->addChild(child);
                s.push(child);
                visited[i.first] = true;
            }
        }
    }

    // 遍历所有未访问的节点
    for (int i = 0; i < NumOfVer; ++i) {
        if (!visited[i]) {
            TreeNode* newRoot = new TreeNode(i);
            s.push(newRoot);
            visited[i] = true;
            while (!s.empty()) {
                TreeNode* cur = s.top();
                s.pop();
                for (auto&& j : adjList[cur->data]) {
                    if (!visited[j.first]) {
                        TreeNode* child = new TreeNode(j.first);
                        cur->addChild(child);
                        s.push(child);
                        visited[j.first] = true;
                    }
                }
            }
            root->addChild(newRoot);
        }
    }

    return root;
}

TreeNode* Graph::bfs_adj_stack(int start) {
    TreeNode* root = new TreeNode(start);
    queue<TreeNode*> q;
    q.push(root);
    vector<bool> visited(NumOfVer, false);
    visited[start] = true;

    while (!q.empty()) {
        TreeNode* cur = q.front();
        q.pop();
        for (auto&& i : adjList[cur->data]) {
            if (!visited[i.first]) {
                TreeNode* child = new TreeNode(i.first);
                cur->addChild(child);
                q.push(child);
                visited[i.first] = true;
            }
        }
    }

    return root;
}
```

- **功能**：基于邻接表的深度、广度优先搜索，生成树并返回树的根节点。
- **实现**：使用队列来存储待访问的节点，遍历过程中构建生成树。

#### 1.4 Dijkstra算法（for循环和优先队列实现）

```cpp

// 使用for循环的Dijkstra算法
void Graph::dijkstra_for(int src, int dest) {
    vector<int> dist(NumOfVer + 1, INT_MAX);
    vector<bool> visited(NumOfVer + 1, false);
    vector<int> prev(NumOfVer + 1, -1);

    while (1) {
        int idx = -1, min_d = INT_MAX;
        dist[src] = 0;
        for (int i = 1; i <= NumOfVer; i++) {
            if (!visited[i] && dist[i] < min_d) {
                min_d = dist[i];
                idx = i;
            }
        }

        if (idx == -1) {
            break;
        }

        if (idx == dest) {
            break;
        }

        visited[idx] = true;
        for (auto&& i : adjList[idx]) {
            if (!visited[i.first] && min_d + i.second < dist[i.first]) {
                dist[i.first] = min_d + i.second;
                prev[i.first] = idx;
            }
        }
    }

    cout << "From " << map_i_s[src] << " to " << map_i_s[dest] << " : " << dist[dest] << endl;
}

// 使用优先队列的Dijkstra算法
int Graph::dijkstra_pq(int src, int dest) {
    vector<int> dist(NumOfVer + 1, INT_MAX);
    vector<bool> visited(NumOfVer + 1, false);
    vector<int> prev(NumOfVer + 1, -1);

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        int u = pq.top().second;
        pq.pop();

        if (u == dest) {
            break;
        }
        if (visited[u])
            continue;
        visited[u] = true;

        for (auto& neighbor : adjList[u]) {
            int v = neighbor.first;
            int weight = neighbor.second;

            if (!visited[v] && dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                prev[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    return dist[dest];
}
```

- **功能**：使用for循环和优先队列实现 Dijkstra 算法，计算从起点到终点的最短路径。其中后者对于最短的计算时间复杂度上更优。
- **实现**：通过for循环或者优先队列来选择当前距离最小的节点，更新其邻居节点的最短路径。

### 2. GUI部分

#### 2.1 主窗口类接口

```cpp
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onContinueBtnClicked();

private:
    RollingBoxY* roll1, *roll2;
    Ui::MainWindow *ui;
    Graph* g;
};
```

- **功能**：主窗口类，负责管理用户界面和图的加载与计算。
- **实现**：通过 `RollingBoxY` 控件选择起点和终点，调用 `Graph` 类的算法计算最短路径。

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

- **功能**：绘制生成树的图形表示。
- **实现**：通过 `QGraphicsView` 和 `QGraphicsScene` 绘制树的节点和边。

## 4. 程序运行方式简要说明

程序已经通过 `windeployqt` 打包好，所有的动态依赖库已经放到 `exe` 所在文件夹，请不要挪动程序 `exe` 所在目录的任何文件，以免发生未知 Bug。

要运行文件，首先打开 `12306` 文件夹，双击运行 `12306.exe` 文件

## 5. 心得和收获

1. **图的遍历算法**：
   - 通过实现深度优先搜索和广度优先搜索，更深刻理解了图的遍历算法的基本原理和实现方式
   - 使用栈和队列来实现非递归遍历，让我对数据结构的应用有了更深的理解

2. **Dijkstra算法**：
   - 实现 Dijkstra 算法的过程中，深入学习了如何使用优先队列来优化最短路径的计算
   - 通过对比递归和非递归、for循环和优先队列等的实现，深刻认识到算法优化的重要性

3. **GUI编程**：
   - 在 GUI 部分，我进一步熟悉了 Qt 的信号和槽机制，能够将前端和后端逻辑进行有效连接

## 6. 不足与反思

尽管程序实现了基本的功能，但由于时间的限制，仍存在一些不足之处：

- **界面设计**：界面设计较为简单，缺乏美观性
- **功能扩展**：部分功能由于时间原因尚未完全实现
- **性能优化**：对于复杂图的处理性能有待优化
- **错误处理**：缺乏完善的错误处理机制，可能导致程序在某些情况下崩溃

在未来的开发中，我将继续完善这些功能，并进一步优化程序的性能和用户体验

## 7. 参考内容

- [Qt 官方文档](https://doc.qt.io/)

## 8. 联系方式

- **邮箱:** liaohr9@mail2.sysu.edu.cn

## 9. 版本信息

- **版本号:** 1.0.0
- **日期:** 2024年12月17日