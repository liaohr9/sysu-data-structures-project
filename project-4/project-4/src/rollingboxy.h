#ifndef ROLLINGBOXY_H
#define ROLLINGBOXY_H

#include <QWidget>
#include <QMouseEvent>
#include <QPainter>
#include <QPropertyAnimation>
#include <QTimer>
#include <QDateTime>

const QString cities[] = {
    "哈尔滨", "长春", "沈阳", "大连", "天津", "北京", "呼和浩特", "兰州",
    "乌鲁木齐", "西宁", "西安", "郑州", "徐州", "上海", "武汉", "成都",
    "昆明", "贵阳", "株洲", "南昌", "福州", "广州", "深圳", "柳州", "南宁"
};

class RollingBoxY : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(int deviation READ readDeviation WRITE setDeviation)

public:
    explicit RollingBoxY(QWidget *parent = 0);

    void setRange(int min,int max); //设置范围
    QString currentCity;          // 当前选中的城市名

public slots:
    int readValue();                //获取当前城市

private:
    QTimer *r_time;

protected:
    int m_minRange;
    int m_maxRange;
    int m_currentIndex;            // 当前城市索引
    bool isDragging;
    int m_deviation;
    int m_mouseSrcPos;
    int m_numSize;
    QPropertyAnimation *homingAni;

    void mousePressEvent(QMouseEvent *);
    void mouseMoveEvent(QMouseEvent *);
    void mouseReleaseEvent(QMouseEvent *);
    void paintEvent(QPaintEvent *);
    void paintCity(QPainter &painter, const QString &city, int deviation); //绘制城市名
    void homing();                                             //使选中的城市回到屏幕中间
    int readDeviation();                                       //获取鼠标移动偏移量，默认为0
    void setDeviation(int n);                                  //设置偏移量
signals:
    void currentCityChanged(const QString &city);              //当前城市改变信号
    void deviationChange(float deviation);                     //偏移量改变信号
};

#endif // ROLLINGBOXY_H
