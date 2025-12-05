#include "binarytreevisualizer.h"
#include <QGraphicsEllipseItem>
#include <QGraphicsTextItem>
#include <QPainter>
#include <QPointF>
#include <QQueue>

// Define the TreeNode structure here
struct TreeNode {
    QString val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(QString x, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};

BinaryTreeVisualizer::BinaryTreeVisualizer(TreeNode* root, QWidget* parent)
    : QGraphicsView(parent), root(root) {
    scene = new QGraphicsScene(this);
    setScene(scene);
}

void BinaryTreeVisualizer::draw() {
    if (!root) return;

    // Clear the scene
    scene->clear();

    // BFS to draw the tree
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

        // Draw the node
        drawNode(currentNode, currentPosition);

        // Enqueue left child
        if (currentNode->left) {
            nodeQueue.enqueue(currentNode->left);
            QPointF leftChildPosition(currentPosition.x() - 100 / (level + 1), currentPosition.y() + 100);
            positionQueue.enqueue(leftChildPosition);
            drawEdge(currentPosition, leftChildPosition);
            nodesInNextLevel++;
        }

        // Enqueue right child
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

void BinaryTreeVisualizer::drawNode(TreeNode* node, const QPointF& position) {
    QGraphicsEllipseItem* ellipse = scene->addEllipse(position.x() - 30, position.y() - 30, 60, 60, QPen(Qt::black), QBrush(Qt::white));

    // 增加文本的字体大小
    QFont font;
    font.setPointSize(16); // 设置字体大小为16
    QGraphicsTextItem* text = scene->addText(node->val, font);
    text->setPos(position.x() - text->boundingRect().width() / 2, position.y() - text->boundingRect().height() / 2);
}

void BinaryTreeVisualizer::drawEdge(const QPointF& from, const QPointF& to) {
    scene->addLine(from.x(), from.y(), to.x(), to.y(), QPen(Qt::black));
}

void BinaryTreeVisualizer::setTree(TreeNode* rt) {
    root = rt;
}
