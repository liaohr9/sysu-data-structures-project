#ifndef BINARYTREEVISUALIZER_H
#define BINARYTREEVISUALIZER_H

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QString>

// Forward declaration of TreeNode
struct TreeNode;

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

#endif // BINARYTREEVISUALIZER_H
