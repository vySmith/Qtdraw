#include "selecttool.h"
#include "vectordocument.h"

SelectTool::SelectTool(VectorDocument *document, QObject *parent)
    : AbstractTool(document, parent)
{
}

void SelectTool::mousePress(const QPointF &pos) {
    // 什么都不做，由 QGraphicsView 自动处理选择
}

void SelectTool::mouseMove(const QPointF &pos) {}

void SelectTool::mouseRelease(const QPointF &pos) {}
