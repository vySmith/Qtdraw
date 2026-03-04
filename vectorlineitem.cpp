// items/vectorlineitem.cpp
#include "vectorlineitem.h"
#include <QPainter>
#include <QPen>
#include <QLineF>
#include <QPolygonF>
#include <QtMath>
#include <QStyleOptionGraphicsItem>
#include <QVector2D>

VectorLineItem::VectorLineItem(const QLineF &line, QGraphicsItem *parent)
    : VectorItem(parent)
    , m_start(line.p1())
    , m_end(line.p2())
{
    // 必须同时启用 selectable 和 movable
    setFlags(ItemIsSelectable | ItemIsMovable);
    setAcceptHoverEvents(true);
    setFlag(QGraphicsItem::ItemSendsGeometryChanges, true);
}

void VectorLineItem::setStrokeColor(const QColor &color)
{
    if (m_strokeColor != color) {
        m_strokeColor = color;
        update();
        emit strokeColorChanged();
    }
}

QVariant VectorLineItem::itemChange(GraphicsItemChange change, const QVariant &value)
{
    // 如果线条的整体位置发生了变化（即用户用鼠标拖走了这根线）
    if (change == ItemPositionHasChanged && scene()) {

        // 切断与起点的连接
        if (m_startNode) {
            setStartNode(nullptr, -1);
        }

        // 切断与终点的连接
        if (m_endNode) {
            setEndNode(nullptr, -1);
        }
    }

    // 必须调用基类的实现，保证正常的移动逻辑
    return VectorItem::itemChange(change, value);
}

void VectorLineItem::setStrokeWidth(qreal width)
{
    if (!qFuzzyCompare(m_strokeWidth, width)) {
        m_strokeWidth = width;
        update();
        emit strokeWidthChanged();
    }
}

QPointF VectorLineItem::startPoint() const { return m_start; }
void VectorLineItem::setStartPoint(const QPointF &p)
{
    if (m_start != p) {
        prepareGeometryChange();
        m_start = p;
        update();
        emit startPointChanged();
    }
}

QPointF VectorLineItem::endPoint() const { return m_end; }
void VectorLineItem::setEndPoint(const QPointF &p)
{
    if (m_end != p) {
        prepareGeometryChange();
        m_end = p;
        update();
        emit endPointChanged();
    }
}

void VectorLineItem::setPenStyle(Qt::PenStyle style)
{
    if (m_penStyle != style) {
        m_penStyle = style;
        update();
        emit penStyleChanged();
    }
}

void VectorLineItem::setHasStartArrow(bool has)
{
    if (m_hasStartArrow != has) {
        m_hasStartArrow = has;
        prepareGeometryChange(); // ← 箭头会影响 boundingRect！
        update();
        emit hasStartArrowChanged();
    }
}

void VectorLineItem::setHasEndArrow(bool has)
{
    if (m_hasEndArrow != has) {
        m_hasEndArrow = has;
        prepareGeometryChange(); // ← 同上
        update();
        emit hasEndArrowChanged();
    }
}

QRectF VectorLineItem::boundingRect() const
{
//    if (m_start == m_end) {
//            // 起点终点重合，退化为一个点
//            qreal extra = (m_strokeWidth + 10) / 2.0;
//            return QRectF(m_start, QSizeF(0, 0)).adjusted(-extra, -extra, extra, extra);
//        }

//        qreal extra = (m_strokeWidth + 10) / 2.0;  // 额外扩展，考虑粗线和鼠标拾取
//        return QRectF(m_start, m_end).adjusted(-extra, -extra, extra, extra);
       qreal extra = (m_strokeWidth + 10) / 2.0;
       qreal left = qMin(m_start.x(), m_end.x());
       qreal right = qMax(m_start.x(), m_end.x());
       qreal top = qMin(m_start.y(), m_end.y());
       qreal bottom = qMax(m_start.y(), m_end.y());
       return QRectF(left - extra, top - extra, right - left + 2*extra, bottom - top + 2*extra);
}

QPainterPath VectorLineItem::shape() const
{
//    QPainterPath path;
//    path.moveTo(m_start);
//    path.lineTo(m_end);

//    QPainterPathStroker stroker;
//    stroker.setWidth(m_strokeWidth + 6); // 拾取容差：6 像素足够
//    return stroker.createStroke(path);

    QPainterPath path;
    path.addRect(boundingRect());
       return path;
}

void VectorLineItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(widget);

    QPen pen(m_strokeColor, m_strokeWidth);
    pen.setStyle(m_penStyle);
    pen.setCapStyle(Qt::RoundCap);
    pen.setJoinStyle(Qt::RoundJoin);
    painter->setPen(pen);
    painter->drawLine(m_start, m_end);

    // === 绘制箭头 ===
    if (m_hasStartArrow || m_hasEndArrow) {
        QPen arrowPen = pen;
        arrowPen.setStyle(Qt::SolidLine); // 箭头必须实线

        const qreal arrowSize = m_strokeWidth * 2.5; // 箭头宽度
        const qreal arrowLength = m_strokeWidth * 2.0; // 箭头长度（沿方向）

        // 辅助函数：绘制单个箭头
        auto drawArrowAt = [&](const QPointF &tip, const QPointF &from) {
            QVector2D dirVec(tip - from);
            if (dirVec.length() == 0) return;

            dirVec.normalize();
            QPointF dir = dirVec.toPointF(); // ✅ 使用 toPointF()，不是 toPoint()
            QPointF perp(-dir.y(), dir.x());

            QPointF base = tip - dir * arrowLength;
            QPointF tip1 = base + perp * arrowSize;
            QPointF tip2 = base - perp * arrowSize;

            QPolygonF poly;
            poly << tip << tip1 << tip2;
            painter->setPen(arrowPen);
            painter->setBrush(m_strokeColor);
            painter->drawPolygon(poly);
        };

        if (m_hasEndArrow) {
            drawArrowAt(m_end, m_start);
        }
        if (m_hasStartArrow) {
            drawArrowAt(m_start, m_end);
        }
    }

    // === 选中高亮 ===
    if (option->state & QStyle::State_Selected) {
        QPen highlightPen(Qt::white, m_strokeWidth + 2);
        highlightPen.setStyle(Qt::DashLine);
        highlightPen.setCapStyle(Qt::RoundCap);
        painter->setPen(highlightPen);
        painter->drawLine(m_start, m_end);
    }
}


void VectorLineItem::setStartNode(VectorItem *node, int portIndex)
{
    if (m_startNode) {
        disconnect(m_startNode, &VectorItem::itemMoved, this, &VectorLineItem::updateLineGeometry);
    }
    m_startNode = node;
    m_startPortIndex = portIndex;
    if (m_startNode) {
        // 绑定节点移动信号 -> 触发本线条更新
        connect(m_startNode, &VectorItem::itemMoved, this, &VectorLineItem::updateLineGeometry);
    }
}

void VectorLineItem::setEndNode(VectorItem *node, int portIndex)
{
    if (m_endNode) {
        disconnect(m_endNode, &VectorItem::itemMoved, this, &VectorLineItem::updateLineGeometry);
    }
    m_endNode = node;
    m_endPortIndex = portIndex;
    if (m_endNode) {
        connect(m_endNode, &VectorItem::itemMoved, this, &VectorLineItem::updateLineGeometry);
    }
}

void VectorLineItem::updateLineGeometry()
{
    // 图形移动时，重新向图形请求锚点的最新位置，并强制更新线条
    if (m_startNode && m_startPortIndex >= 0) {
        QVector<QPointF> ports = m_startNode->getPorts();
        if (m_startPortIndex < ports.size()) {
            //setStartPoint(ports[m_startPortIndex]); // 注意：这会触发 startPointChanged
            setStartPoint(mapFromScene(ports[m_startPortIndex]));
        }
    }
    if (m_endNode && m_endPortIndex >= 0) {
        QVector<QPointF> ports = m_endNode->getPorts();
        if (m_endPortIndex < ports.size()) {
            //setEndPoint(ports[m_endPortIndex]);
            setStartPoint(mapFromScene(ports[m_endPortIndex]));
        }
    }
}
