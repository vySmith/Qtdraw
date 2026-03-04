#include "vectorrectitem.h"
#include <QPainter>
#include <QStyleOptionGraphicsItem>  // ← 关键！必须包含此头文件
#include <QPen>
#include <QBrush>
#include <QStyle>

VectorRectItem::VectorRectItem(const QRectF &rect, QGraphicsItem *parent)
    : VectorItem(parent), m_rect(rect)
{
    setFlags(QGraphicsItem::ItemIsSelectable |
             QGraphicsItem::ItemIsMovable |
             QGraphicsItem::ItemSendsGeometryChanges);
    setPos(m_rect.topLeft());
    m_rect.moveTopLeft(QPointF(0, 0));
}

void VectorRectItem::setRect(const QRectF &rect)
{
    if (m_rect == rect) return;
    prepareGeometryChange();
    m_rect = rect;
    setPos(m_rect.topLeft());
    m_rect.moveTopLeft(QPointF(0, 0));
    update();
    emit rectChanged();
}

QRectF VectorRectItem::boundingRect() const
{
//    return m_rect.adjusted(-m_strokeWidth / 2, -m_strokeWidth / 2,
//                           m_strokeWidth / 2, m_strokeWidth / 2);

    // 原本的线宽补偿
       qreal adjust = m_strokeWidth / 2.0;

       // 新增：为蓝色的锚点小圆圈留出空间 (半径4.0 + 画笔宽度 + 安全余量)
       qreal anchorAdjust = 6.0;

       qreal totalAdjust = adjust + anchorAdjust;

       return m_rect.adjusted(-totalAdjust, -totalAdjust, totalAdjust, totalAdjust);
}


// 新增：计算 4 个锚点的绝对坐标
QVector<QPointF> VectorRectItem::getPorts() const
{
    QVector<QPointF> ports;
    QRectF r = m_rect;

    // 转换为 Scene 坐标返回：上、右、下、左
    ports.append(mapToScene(r.center().x(), r.top()));
    ports.append(mapToScene(r.right(), r.center().y()));
    ports.append(mapToScene(r.center().x(), r.bottom()));
    ports.append(mapToScene(r.left(), r.center().y()));

    return ports;
}

void VectorRectItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(widget)

    painter->setRenderHint(QPainter::Antialiasing);
    QPen pen(m_strokeColor, m_strokeWidth);
    pen.setJoinStyle(Qt::RoundJoin);
    painter->setPen(pen);
    painter->setBrush(m_fillColor);
    painter->drawRect(m_rect);

    // 🔹 添加选中状态的视觉反馈（蓝色虚线框）
    if (option->state & QStyle::State_Selected) {
        QPen highlightPen(Qt::blue, 2, Qt::DashLine);
        highlightPen.setCosmetic(true); // 像素对齐，不随缩放变粗
        painter->setPen(highlightPen);
        painter->setBrush(Qt::NoBrush);
        painter->drawRect(m_rect.adjusted(-1, -1, 1, 1)); // 稍微外扩
    }

    // 新增：绘制控制点（锚点）
        if (option->state & QStyle::State_Selected) {
            painter->setPen(QPen(Qt::blue, 1.5));
            painter->setBrush(Qt::white);

            qreal r = 4.0; // 锚点小圆的半径

            // 我们只需要画在局部坐标边缘即可
            QPointF top(m_rect.center().x(), m_rect.top());
            QPointF right(m_rect.right(), m_rect.center().y());
            QPointF bottom(m_rect.center().x(), m_rect.bottom());
            QPointF left(m_rect.left(), m_rect.center().y());

            painter->drawEllipse(top, r, r);
            painter->drawEllipse(right, r, r);
            painter->drawEllipse(bottom, r, r);
            painter->drawEllipse(left, r, r);
        }
}
