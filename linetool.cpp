// tools/linetool.cpp
#include "linetool.h"
#include "vectordocument.h"
#include "undocommands.h"
#include "vectorlineitem.h"
#include "vectorrectitem.h" // 需要判断图元

// 辅助函数：寻找距离指定位置最近的锚点
struct SnapResult {
    VectorItem *node = nullptr;
    int portIndex = -1;
    QPointF snapPos;
};

static SnapResult findNearestPort(QGraphicsScene *scene, const QPointF &pos, double threshold = 15.0) {
    SnapResult result;
    result.snapPos = pos; // 默认不吸附，返回原位置
    double minDistance = threshold;

    // 遍历鼠标周围的图形
    for (QGraphicsItem *item : scene->items(QRectF(pos.x() - threshold, pos.y() - threshold, threshold * 2, threshold * 2))) {
        if (auto vectorItem = dynamic_cast<VectorItem*>(item)) {
            // 不能连线条自己
            if (dynamic_cast<VectorLineItem*>(item)) continue;

            QVector<QPointF> ports = vectorItem->getPorts();
            for (int i = 0; i < ports.size(); ++i) {
                double dist = QLineF(pos, ports[i]).length();
                if (dist < minDistance) {
                    minDistance = dist;
                    result.node = vectorItem;
                    result.portIndex = i;
                    result.snapPos = ports[i];
                }
            }
        }
    }
    return result;
}


LineTool::LineTool(VectorDocument *document, QObject *parent)
    : AbstractTool(document, parent), m_tempLine(nullptr)
{
}

LineTool::~LineTool()
{
    if (m_tempLine && m_document) {
        m_document->scene()->removeItem(m_tempLine);
        delete m_tempLine;
    }
}

//void LineTool::mousePress(const QPointF &pos)
//{
//    if (!m_document) return;
//    m_startPos = pos;
//    m_tempLine = new VectorLineItem(QLineF(pos, pos), nullptr);
//    m_tempLine->setFlag(QGraphicsItem::ItemIsSelectable, false);
//    m_tempLine->setFlag(QGraphicsItem::ItemIsMovable, false);
//    m_document->scene()->addItem(m_tempLine);
//}

//void LineTool::mouseMove(const QPointF &pos)
//{
//    if (m_tempLine) {
//        m_tempLine->setEndPoint(pos);
//    }
//}

//void LineTool::mouseRelease(const QPointF &pos)
//{
//    if (!m_tempLine || !m_document) return;

//    m_tempLine->setEndPoint(pos);
//    m_tempLine->setFlag(QGraphicsItem::ItemIsSelectable, true);
//    m_tempLine->setFlag(QGraphicsItem::ItemIsMovable, true);

//    auto cmd = new AddItemCommand(m_document, m_tempLine);
//    m_document->undoStack()->push(cmd);
//    m_tempLine = nullptr;
//}

// 在 mousePress 中处理起点吸附
void LineTool::mousePress(const QPointF &pos)
{
    if (!m_document) return;



    // 寻找起点吸附
    SnapResult snap = findNearestPort(m_document->scene(), pos);
    m_startPos = snap.snapPos;

    m_tempLine = new VectorLineItem(QLineF(m_startPos, m_startPos), nullptr);
    m_tempLine->setFlag(QGraphicsItem::ItemIsSelectable, false);
    m_tempLine->setFlag(QGraphicsItem::ItemIsMovable, false);

    // 记录起点绑定的节点
    if (snap.node) {
        m_tempLine->setStartNode(snap.node, snap.portIndex);
    }

    m_document->scene()->addItem(m_tempLine);
}

// 在 mouseRelease 中处理终点吸附
void LineTool::mouseRelease(const QPointF &pos)
{
    if (!m_tempLine || !m_document) return;

    // 寻找终点吸附
    SnapResult snap = findNearestPort(m_document->scene(), pos);
    m_tempLine->setEndPoint(snap.snapPos);

    if (snap.node) {
        m_tempLine->setEndNode(snap.node, snap.portIndex);
    }

    m_tempLine->setFlag(QGraphicsItem::ItemIsSelectable, true);
    m_tempLine->setFlag(QGraphicsItem::ItemIsMovable, true);

    auto cmd = new AddItemCommand(m_document, m_tempLine);
    m_document->undoStack()->push(cmd);
    m_tempLine = nullptr;
}

void LineTool::mouseMove(const QPointF &pos)
{
    if (!m_tempLine) return;

    // 在拖拽过程中，也要实时寻找附近的锚点
    SnapResult snap = findNearestPort(m_document->scene(), pos);

    // 如果找到了锚点，线条终点自动吸附过去；如果没有，就跟着鼠标走
    m_tempLine->setEndPoint(snap.snapPos);
}
