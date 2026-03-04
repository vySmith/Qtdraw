#include "rectangletool.h"
#include "vectordocument.h"
#include "undocommands.h"
#include <QPen>
#include <QBrush>

RectangleTool::RectangleTool(VectorDocument *document, QObject *parent)
    : AbstractTool(document, parent), m_tempRect(nullptr)
{
}

RectangleTool::~RectangleTool()
{
    if (m_tempRect && m_document) {
            m_document->scene()->removeItem(m_tempRect);
            delete m_tempRect;
            m_tempRect = nullptr;
        }
}

void RectangleTool::mousePress(const QPointF &pos)
{
    m_startPos = pos;
//    m_tempRect = m_document->scene()->addRect(0, 0, 0, 0);
//    QPen pen(Qt::black, 2);
//    m_tempRect->setPen(pen);
//    m_tempRect->setBrush(Qt::transparent);

    m_tempRect = new VectorRectItem(QRectF(), nullptr);
    m_document->scene()->addItem(m_tempRect);
    m_tempRect->setFlag(QGraphicsItem::ItemIsSelectable, false);
}

void RectangleTool::mouseMove(const QPointF &pos)
{
//    if (!m_tempRect) return;
//    qreal x = qMin(m_startPos.x(), pos.x());
//    qreal y = qMin(m_startPos.y(), pos.y());
//    qreal w = qAbs(pos.x() - m_startPos.x());
//    qreal h = qAbs(pos.y() - m_startPos.y());
//    m_tempRect->setRect(x, y, w, h);

    if (!m_tempRect) return;
    QRectF rect(m_startPos, pos);
    rect = rect.normalized();
    m_tempRect->setRect(rect);
}

void RectangleTool::mouseRelease(const QPointF &pos)
{
//    if (!m_tempRect) return;
//    // 此时矩形已添加到 scene，保留它
//    m_tempRect = nullptr; // 防止析构时 delete

    if (!m_tempRect) return;
    // 现在它是正式 item，保留它
    m_tempRect->setFlag(QGraphicsItem::ItemIsSelectable, true);
    // 启用交互（可选中、可移动）

    m_tempRect->setFlag(QGraphicsItem::ItemIsMovable, true);

    // ⭐ 关键：将“添加此矩形”作为一个撤销命令压入栈
    auto cmd = new AddItemCommand(m_document, m_tempRect);
    m_document->undoStack()->push(cmd); // 此后 m_tempRect 生命周期由 scene 和 undoStack 管理

    m_tempRect = nullptr;

}
