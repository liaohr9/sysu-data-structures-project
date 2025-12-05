#include "graph.h"


// 向邻接多重表添加边
void Graph::adjMulListAddEdge(int a, int b, int dist) {
    Edge* e = new Edge(a, b, dist);

    if (adjMulList[a]->firstEdge == nullptr) {
        adjMulList[a]->firstEdge = e;
    } else {
        Edge *p, *q;
        p = q = adjMulList[a]->firstEdge;
        while (true) {
            if (p && a == p->i) {
                q = p;
                p = p->ilink;
            } else if (p && a == p->j) {
                q = p;
                p = p->jlink;
            } else {
                break;
            }
        }
        if (a == q->i) {
            q->ilink = e;
        } else {
            q->jlink = e;
        }
    }

    if (adjMulList[b]->firstEdge == nullptr) {
        adjMulList[b]->firstEdge = e;
    } else {
        Edge *p, *q;
        p = q = adjMulList[b]->firstEdge;
        while (true) {
            if (p && b == p->i) {
                q = p;
                p = p->ilink;
            } else if (p && b == p->j) {
                q = p;
                p = p->jlink;
            } else {
                break;
            }
        }
        if (a == q->i) {
            q->ilink = e;
        } else {
            q->jlink = e;
        }
    }
}

// 向邻接表添加边
void Graph::adjListAddEdge(int a, int b, int dist) {
    adjList[a].push_back({b, dist});
    adjList[b].push_back({a, dist});
}

// 使用栈的深度优先搜索（邻接多重表）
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

// 使用栈的广度优先搜索（邻接表）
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

    // 遍历所有未访问的节点
    for (int i = 0; i < NumOfVer; ++i) {
        if (!visited[i]) {
            TreeNode* newRoot = new TreeNode(i);
            q.push(newRoot);
            visited[i] = true;
            while (!q.empty()) {
                TreeNode* cur = q.front();
                q.pop();
                for (auto&& j : adjList[cur->data]) {
                    if (!visited[j.first]) {
                        TreeNode* child = new TreeNode(j.first);
                        cur->addChild(child);
                        q.push(child);
                        visited[j.first] = true;
                    }
                }
            }
            root->addChild(newRoot);
        }
    }

    return root;
}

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
    vector<int> dist(NumOfVer + 1, INT_MAX);    // 存储从源节点到每个节点的最短距离
    vector<bool> visited(NumOfVer + 1, false);  // 记录节点是否被访问过
    vector<int> prev(NumOfVer + 1, -1);         // 记录路径中的前驱节点

    // 优先队列，存储 {distance, node}，距离小的优先级高
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    // 初始化源节点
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
            int v = neighbor.first;        // 相邻节点
            int weight = neighbor.second;  // 边的权重

            if (!visited[v] && dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                prev[v] = u;
                pq.push({dist[v], v});  // 将更新后的节点加入优先队列
            }
        }
    }

//    cout << "From " << map_i_s[src] << " to " << map_i_s[dest] << " : " << dist[dest] << endl;
    return dist[dest];
}

// 图的析构函数，删除所有顶点
Graph::~Graph() {
    for (auto v : adjMulList) {
        delete v;
    }
}

// 从文件加载图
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

// 从标准输入加载图，用于调试
void Graph::DebugLoadGraph() {
    cin >> NumOfVer >> NumOfEdge;
    adjList.resize(NumOfVer + 1);
    for (int i = 0; i < NumOfVer; i++) {
        string name;
        cin >> name;
        map_s_i[name] = i;
        map_i_s.push_back(name);
        Vertex* v = new Vertex(i);
        adjMulList.push_back(v);
    }
    for (int i = 0; i < NumOfEdge; i++) {
        int a, b, dist;
        cin >> a >> b >> dist;
        adjMulListAddEdge(a, b, dist);
        adjListAddEdge(a, b, dist);
    }
    DebugPrintGraph();
    cout << "-----------------" << endl;
    DebugPrintAdjList();
}

// 打印邻接多重表
void Graph::DebugPrintGraph() {
    for (int i = 0; i < NumOfVer; i++) {
        cout << map_i_s[i] << "-->";
        Edge* p = adjMulList[i]->firstEdge;
        while (p) {
            cout << "(" << map_i_s[p->i] << ", " << map_i_s[p->j] << ", " << p->weight << ") -> ";
            if (p->i == i) {
                p = p->ilink;
            } else {
                p = p->jlink;
            }
        }
        cout << endl;
    }
    cout << "----------------" << endl;
}

// 打印邻接表
void Graph::DebugPrintAdjList() {
    for (int i = 0; i < NumOfVer; i++) {
        cout << map_i_s[i] << "-->";
        for (auto&& j : adjList[i]) {
            cout << "(" << map_i_s[j.first] << ", " << j.second << ") -> ";
        }
        cout << endl;
    }
    cout << "----------------" << endl;
}

// 调试邻接多重表的深度优先搜索和广度优先搜索
void DebugMulDfsBfs(Graph& g) {
    auto res = g.dfs_mul_stack(0);
    cout << res << endl;

    cout << "----------------" << endl;
    auto res2 = g.bfs_mul_stack(0);
    cout << res2 << endl;

    cout << "----------------" << endl;
}

// 调试邻接表的深度优先搜索和广度优先搜索
void DebugAdjDfsBfs(Graph& g) {
    TreeNode* root = g.dfs_adj_stack(0);
    root->print();
    delete root;
    cout << "\n----------------" << endl;
    TreeNode* root2 = g.bfs_adj_stack(0);
    root2->print();
    cout << "\n----------------" << endl;
    delete root2;
}

void Graph::loadTrain() {
    QFile file("E:\\0Code\\QtApp\\12306\\build-12306-Desktop_Qt_5_12_12_MinGW_64_bit-Debug\\debug\\train.in");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        cout << "Error: file not found\n";
    } else {
        cout << "Found: load successfully" << endl;
        QTextStream in(&file);
//        DebugLoadGraph();  // 加载图
        in.setCodec("UTF-8");
        in >> NumOfVer >> NumOfEdge;
        adjList.resize(NumOfVer + 1);
        for (int i = 0; i < NumOfVer; i++) {
            QString name;
            in >> name;
            map_s_i[name.toStdString()] = i;
            map_i_s.push_back(name.toStdString());
            Vertex* v = new Vertex(i);
            adjMulList.push_back(v);
        }
        for (int i = 0; i < NumOfEdge; i++) {
            int a, b, dist;
            in >> a >> b >> dist;
            adjMulListAddEdge(a, b, dist);
            adjListAddEdge(a, b, dist);
        }
//        DebugPrintGraph();
//        cout << "-----------------" << endl;
//        DebugPrintAdjList();

//        std::cout << "done" << std::endl;
//        this->DebugPrintGraph();  // 打印图
    }
}

//int main() {
//    freopen("debugin", "r", stdin);
//    Graph g;
//    g.DebugLoadGraph();

//    DebugMulDfsBfs(g);

//    DebugAdjDfsBfs(g);

//    g.dijkstra_pq(8, 22);
//    return 0;
//}
