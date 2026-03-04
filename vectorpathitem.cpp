#include "vectorpathitem.h"
#include <QPainter>
#include <QStyleOptionGraphicsItem>

VectorPathItem::VectorPathItem(const QPainterPath &path, QGraphicsItem *parent)
    : VectorItem(parent), m_path(path)
{
    // 路径通常不需要填充色，设为透明，但在基类中已默认透明
}

void VectorPathItem::setPath(const QPainterPath &path)
{
    if (m_path != path) {
        prepareGeometryChange(); // 关键：通知场景边界已变
        m_path = path;
        update();
        emit pathChanged();
    }
}

QRectF VectorPathItem::boundingRect() const
{
    // 考虑线宽的一半作为扩充边界
    qreal adjust = (m_strokeWidth + 10) / 2.0;
    return m_path.boundingRect().adjusted(-adjust, -adjust, adjust, adjust);
}

QPainterPath VectorPathItem::shape() const
{
    // 用于碰撞检测/点击选择。使用 Stoker 将路径轮廓化，更容易选中细线
    QPainterPathStroker stroker;
    stroker.setWidth(m_strokeWidth > 10 ? m_strokeWidth : 10); // 最小点击区域为10px
    return stroker.createStroke(m_path);
}

void VectorPathItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(widget);

    QPen pen(m_strokeColor, m_strokeWidth);
    pen.setCapStyle(Qt::RoundCap); // 圆头让自由绘制更平滑
    pen.setJoinStyle(Qt::RoundJoin);

    // 处理选中状态
    if (option->state & QStyle::State_Selected) {
        pen.setStyle(Qt::DashLine); // 选中时虚线或者用辅助框
    } else {
        pen.setStyle(Qt::SolidLine);
    }

    painter->setPen(pen);
    painter->setBrush(Qt::NoBrush); // 自由绘制通常不填充
    painter->drawPath(m_path);

    // 如果选中，还是画个框比较清晰
    if (option->state & QStyle::State_Selected) {
        QPen boxPen(Qt::blue, 1, Qt::DashLine);
        boxPen.setCosmetic(true);
        painter->setPen(boxPen);
        painter->setBrush(Qt::NoBrush);
        painter->drawRect(boundingRect());
    }
}
