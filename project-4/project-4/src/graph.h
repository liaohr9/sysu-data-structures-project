#ifndef GRAPH_H
#define GRAPH_H


#include <fstream>
#include <iostream>
#include <queue>
#include <stack>
#include <string>
#include <unordered_map>
#include <vector>

#include <QFile>
#include <QTextStream>


using namespace std;

// 树节点结构体
struct TreeNode {
    int data;  // 节点数据
    vector<TreeNode*> children;  // 子节点列表

    TreeNode(int data) : data(data) {}

    // 添加子节点
    void addChild(TreeNode* child) {
        children.push_back(child);
    }

    // 打印节点及其子节点
    void print() {
        cout << data << " ";
        for (auto child : children) {
            child->print();
        }
    }

    // 析构函数，递归删除子节点
    ~TreeNode() {
        for (auto child : children) {
            delete child;
        }
    }
};

// 边结构体
struct Edge {
    int i, j;  // 边的两个端点
    Edge *ilink, *jlink;  // 链接到其他边的指针
    int weight;  // 边的权重

    Edge(int i, int j, int w = 0) : i(i), j(j), ilink(nullptr), jlink(nullptr), weight(w) {}

    // 析构函数，递归删除链接的边
    ~Edge() {
        if (ilink) {
            delete ilink;
        }
        if (jlink) {
            delete jlink;
        }
    }
};

// 顶点结构体
struct Vertex {
    int id;  // 顶点编号
    Edge* firstEdge = nullptr;  // 指向第一条边的指针

    Vertex(int id) : id(id) {}
};

// 图类
class Graph {
public:
    unordered_map<string, int> map_s_i;  // 字符串到整数的映射表
    vector<string> map_i_s;  // 整数到字符串的映射表

    vector<Vertex*> adjMulList;  // 邻接多重表
    vector<vector<pair<int, int>>> adjList;  // 邻接表

    int NumOfVer = 0, NumOfEdge = 0;  // 顶点数和边数

public:
    Graph() = default;
    ~Graph();

    void LoadGraph(const char* filename);  // 从文件加载图
    void DebugLoadGraph();  // 从标准输入加载图，用于调试
    void DebugPrintGraph();  // 打印邻接多重表
    void DebugPrintAdjList();  // 打印邻接表

    void adjMulListAddEdge(int a, int b, int dist);  // 向邻接多重表添加边
    void adjListAddEdge(int a, int b, int dist);  // 向邻接表添加边

    string dfs_mul_stack(int start);  // 使用栈的深度优先搜索（邻接多重表）
    string bfs_mul_stack(int start);  // 使用栈的广度优先搜索（邻接多重表）

    TreeNode* dfs_adj_stack(int start);  // 使用栈的深度优先搜索（邻接表）
    TreeNode* bfs_adj_stack(int start);  // 使用栈的广度优先搜索（邻接表）

    void dijkstra_for(int start, int dest);  // 使用for循环的Dijkstra算法
    int dijkstra_pq(int start, int dest);  // 使用优先队列的Dijkstra算法

    void loadTrain();
};

#endif // GRAPH_H
