#include "freehandtool.h"
#include "vectorpathitem.h"
#include "vectordocument.h"
#include "undocommands.h"

FreehandTool::FreehandTool(VectorDocument *document, QObject *parent)
    : AbstractTool(document, parent)
{
}

FreehandTool::~FreehandTool()
{
    if (m_tempItem) {
        delete m_tempItem;
    }
}

void FreehandTool::mousePress(const QPointF &pos)
{
    if (!m_document) return;

    // 1. 初始化路径
    m_currentPath = QPainterPath();
    m_currentPath.moveTo(pos);

    // 2. 创建临时 Item 并添加到场景 (为了实时显示)
    m_tempItem = new VectorPathItem(m_currentPath);
    m_tempItem->setStrokeColor(Qt::black); // 这里可以从 PropertyPanel 获取当前颜色
    m_tempItem->setStrokeWidth(2.0);

    // 绘制过程中不可选中
    m_tempItem->setFlag(QGraphicsItem::ItemIsSelectable, false);

    m_document->scene()->addItem(m_tempItem);
}

void FreehandTool::mouseMove(const QPointF &pos)
{
    if (!m_tempItem) return;

    // 3. 添加线段并更新 Item
    // 优化：如果距离太近不添加点，可以减少锯齿和数据量
    if (m_currentPath.currentPosition() != pos) {
        m_currentPath.lineTo(pos);
        m_tempItem->setPath(m_currentPath);
    }
}

void FreehandTool::mouseRelease(const QPointF &pos)
{
    if (!m_tempItem) return;

    // 4. 结束绘制
    m_currentPath.lineTo(pos);
    m_tempItem->setPath(m_currentPath);

    // 恢复可选中状态
    m_tempItem->setFlag(QGraphicsItem::ItemIsSelectable, true);
    m_tempItem->setFlag(QGraphicsItem::ItemIsMovable, true);

    // 5. 提交到撤销栈
    // AddItemCommand 会处理 item 的 ownership，所以我们将 m_tempItem 置空
    auto cmd = new AddItemCommand(m_document, m_tempItem);
    m_document->undoStack()->push(cmd);

    m_tempItem = nullptr;
}
