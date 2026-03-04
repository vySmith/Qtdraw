#include "vectorimageitem.h"
#include <QPainter>
#include <QStyleOptionGraphicsItem>

VectorImageItem::VectorImageItem(const QPixmap &pixmap, QGraphicsItem *parent)
    : VectorItem(parent), m_pixmap(pixmap)
{
    setFlags(QGraphicsItem::ItemIsSelectable |
             QGraphicsItem::ItemIsMovable |
             QGraphicsItem::ItemSendsGeometryChanges);
}

void VectorImageItem::setPixmap(const QPixmap &pixmap)
{
    prepareGeometryChange();
    m_pixmap = pixmap;
    update();
    emit pixmapChanged();
}

QRectF VectorImageItem::boundingRect() const
{
    // 边界就是图片的尺寸
    return QRectF(QPointF(0, 0), m_pixmap.size());
}

void VectorImageItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(widget);

    // 绘制图片
    if (!m_pixmap.isNull()) {
        painter->drawPixmap(0, 0, m_pixmap);
    }

    // 选中时的蓝色虚线框
    if (option->state & QStyle::State_Selected) {
        QPen highlightPen(Qt::blue, 2, Qt::DashLine);
        highlightPen.setCosmetic(true);
        painter->setPen(highlightPen);
        painter->setBrush(Qt::NoBrush);
        painter->drawRect(boundingRect());
    }
}
