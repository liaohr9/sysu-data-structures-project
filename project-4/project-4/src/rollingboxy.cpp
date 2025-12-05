#include "rollingboxy.h"
#include <QTimer>
#include <QStringList>

RollingBoxY::RollingBoxY(QWidget *parent) :
    QWidget(parent),
    m_minRange(0),            // 最小索引
    m_maxRange(23),           // 最大索引（城市数 - 1）
    isDragging(false),
    m_deviation(0),
    m_numSize(20)             // 这里可以根据需要调整字体大小
{
    this->setWindowFlags(windowFlags() &~Qt::WindowMinMaxButtonsHint);
    this->setStyleSheet("background:white;");
    homingAni = new QPropertyAnimation(this,"deviation");
    homingAni->setDuration(300);
    homingAni->setEasingCurve(QEasingCurve::OutQuad);

    // 默认选中的城市索引
    m_currentIndex = 0;
    currentCity = cities[m_currentIndex];
}

// 设置范围
void RollingBoxY::setRange(int min, int max){
    m_minRange = min;
    m_maxRange = max;

    if (m_currentIndex < min)
        m_currentIndex = min;
    if (m_currentIndex > max)
        m_currentIndex = max;

    repaint();
}

// 获取当前城市
int RollingBoxY::readValue(){
    return m_currentIndex;
}

// 鼠标按下事件
void RollingBoxY::mousePressEvent(QMouseEvent *e){
    homingAni->stop();
    isDragging = true;
    m_mouseSrcPos = e->pos().y();
}

// 鼠标移动事件
void RollingBoxY::mouseMoveEvent(QMouseEvent *e){
    if (isDragging)
    {
        if ((m_currentIndex == m_minRange && e->pos().y() >= m_mouseSrcPos) ||
            (m_currentIndex == m_maxRange && e->pos().y() <= m_mouseSrcPos))
            return;

        m_deviation = e->pos().y() - m_mouseSrcPos;

        if (m_deviation > (height()-1)/4)
            m_deviation = (height()-1)/4;
        else if (m_deviation < -(height()-1)/4)
            m_deviation = -(height()-1)/4;

        emit deviationChange((float)m_deviation / ((height() - 1) / 5));
        repaint();
    }
}

// 鼠标松开事件
void RollingBoxY::mouseReleaseEvent(QMouseEvent *){
    if (isDragging)    {
        isDragging = false;
        homing();
    }
}

// 绘图事件
void RollingBoxY::paintEvent(QPaintEvent *){
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    int Width = width() - 1;
    int Height = height() - 1;

    if (m_deviation >= Height / 4 && m_currentIndex > m_minRange)
    {
        m_mouseSrcPos += Height / 4;
        m_deviation -= Height / 4;
        m_currentIndex--;
    }
    if (m_deviation <= -Height / 4 && m_currentIndex < m_maxRange)
    {
        m_mouseSrcPos -= Height / 4;
        m_deviation += Height / 4;
        m_currentIndex++;
    }

    // 绘制当前城市
    paintCity(painter, cities[m_currentIndex], m_deviation);

    // 绘制两侧城市
    if (m_currentIndex != m_minRange)
        paintCity(painter, cities[m_currentIndex - 1], m_deviation - Height / 4);
    if (m_currentIndex != m_maxRange)
        paintCity(painter, cities[m_currentIndex + 1], m_deviation + Height / 4);

    // 进一步绘制两侧的城市
    if (m_deviation >= 0 && m_currentIndex - 2 >= m_minRange)
        paintCity(painter, cities[m_currentIndex - 2], m_deviation - Height / 2);
    if (m_deviation <= 0 && m_currentIndex + 2 <= m_maxRange)
        paintCity(painter, cities[m_currentIndex + 2], m_deviation + Height / 2);
}


// 绘制城市
void RollingBoxY::paintCity(QPainter &painter, const QString &city, int deviation){
    int Width = this->width() - 1;
    int Height = this->height() - 1;

    // 使用一个类似数字的字体，增强滚动效果的视觉一致性
    QFont font("Courier", 384);  // 使用"Courier"字体，通常用于数字显示
    font.setPixelSize(384);
    font.setBold(true);
    painter.setFont(font);

    // 设置透明度，确保滚动时视觉效果平滑
    int transparency = 255 - 510 * qAbs(deviation) / Height;
    int height = Height / 2 - 3 * qAbs(deviation) / 5;
    int y = Height / 2 + deviation - height / 2;

    painter.setPen(QColor(0, 0, 0, transparency));
    painter.drawText(QRectF(0, y, Width, height),
                     Qt::AlignCenter,
                     city);
}

// 矫正城市位置
void RollingBoxY::homing(){
    if (m_deviation > height() / 8)
    {
        homingAni->setStartValue((height() - 1) / 8 - m_deviation);
        homingAni->setEndValue(0);
        m_currentIndex--;
    }
    else if (m_deviation > -height() / 8)
    {
        homingAni->setStartValue(m_deviation);
        homingAni->setEndValue(0);
    }
    else if (m_deviation < -height() / 8)
    {
        homingAni->setStartValue(-(height() - 1) / 8 - m_deviation);
        homingAni->setEndValue(0);
        m_currentIndex++;
    }
    emit currentCityChanged(cities[m_currentIndex]);
    homingAni->start();
}

// 获取偏移量
int RollingBoxY::readDeviation(){
    return m_deviation;
}

// 设置偏移量
void RollingBoxY::setDeviation(int n){
    m_deviation = n;
    repaint();
}
