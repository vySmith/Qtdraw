#include "vectoritem.h"
#include <QPainter>
#include "vectoritem.h"
#include "vectordocument.h"
#include "undocommands.h"
#include <QGraphicsSceneMouseEvent>
#include <QGraphicsScene>


VectorItem::VectorItem(QGraphicsItem *parent)
    : QGraphicsObject(parent)
{
    // 生成无横杠的纯文本 UUID
    m_uuid = QUuid::createUuid().toString(QUuid::WithoutBraces);
    setFlags(QGraphicsItem::ItemIsSelectable | QGraphicsItem::ItemIsMovable);
}

void VectorItem::setFillColor(const QColor &color)
{
    if (m_fillColor != color) {
        m_fillColor = color;
        update(); // 触发重绘
        emit fillColorChanged();
    }
}

void VectorItem::setStrokeColor(const QColor &color)
{
    if (m_strokeColor != color) {
        m_strokeColor = color;
        update();
        emit strokeColorChanged();
    }
}

void VectorItem::setStrokeWidth(qreal width)
{
    if (qFuzzyCompare(m_strokeWidth, width)) return;
    m_strokeWidth = width;
    update();
    emit strokeWidthChanged();
}


QVariant VectorItem::itemChange(GraphicsItemChange change, const QVariant &value)
{
    // 当图形的位置或矩阵发生改变时，发出信号通知连接的线条
    if (change == ItemPositionHasChanged || change == ItemTransformHasChanged) {
        emit itemMoved();
    }
    return QGraphicsObject::itemChange(change, value);
}



// ... existing code ...

void VectorItem::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    // 记录移动前的位置
    m_pressPos = this->pos();
    m_isMoving = true;
    QGraphicsObject::mousePressEvent(event); // 必须调用基类以维持默认的选择/移动行为
}

void VectorItem::mouseReleaseEvent(QGraphicsSceneMouseEvent *event)
{
    QGraphicsObject::mouseReleaseEvent(event);

    if (m_isMoving) {
        if (this->pos() != m_pressPos) {
            // 发生了移动，推送到撤销栈
            auto scene = this->scene();
            if (scene) {
                // 通过 scene 找到 Document (比较 hack 的方式，或者让 item 持有 doc 指针)
                // 更好的方式是在 MainWindow 或 Tool 中管理，但在 Item 内部处理最简单
                if (auto docObj = scene->parent()) { // 假设 scene 的 parent 是 VectorDocument
                     if (auto doc = qobject_cast<VectorDocument*>(docObj)) {
                         doc->undoStack()->push(new GeometryChangeCommand(this, m_pressPos, this->pos(),false));
                     }
                }
            }
        }
        m_isMoving = false;
    }
}
