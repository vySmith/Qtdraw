#include "canvasview.h"
#include "toolmanager.h"
#include <QWheelEvent>
#include <QMouseEvent>
#include <QScrollBar>

CanvasView::CanvasView(QWidget *parent)
    : QGraphicsView(parent)
{
    setRenderHint(QPainter::Antialiasing);
    setRenderHint(QPainter::SmoothPixmapTransform);
    setDragMode(QGraphicsView::RubberBandDrag); // 支持框选
    setOptimizationFlag(QGraphicsView::DontAdjustForAntialiasing);
    setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
}

CanvasView::CanvasView(QGraphicsScene *scene, QWidget *parent)
    : QGraphicsView(scene, parent)
{
    setRenderHint(QPainter::Antialiasing);
    setDragMode(QGraphicsView::RubberBandDrag);
}

void CanvasView::setToolManager(ToolManager *manager)
{
    m_toolManager = manager;
    // 监听工具切换
    connect(manager, &ToolManager::currentToolChanged, this,
        [this](ToolManager::ToolType type) {
            m_isInDrawingMode = (type != ToolManager::Select);
        });

}

void CanvasView::wheelEvent(QWheelEvent *event)
{
    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    double scaleFactor = 1.15;
    if (event->angleDelta().y() > 0) {
        scale(scaleFactor, scaleFactor);
    } else {
        scale(1.0 / scaleFactor, 1.0 / scaleFactor); // ← 注意：这里也应该是 1/scaleFactor（之前写错了）
    }
}

void CanvasView::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::MiddleButton ||
        (event->button() == Qt::LeftButton && event->modifiers() == Qt::ShiftModifier)) {
        m_isPanning = true;
        m_lastPanPos = event->pos();
        setCursor(Qt::ClosedHandCursor);
        event->accept();
        return;
    }

    // 只有在绘制模式（如 Rectangle）才拦截左键
    if (m_isInDrawingMode && event->button() == Qt::LeftButton) {
        m_toolManager->mousePress(mapToScene(event->pos()));
        event->accept();
        return;
    }


    QGraphicsView::mousePressEvent(event);
}

void CanvasView::mouseMoveEvent(QMouseEvent *event)
{
    if (m_isPanning) {
        auto delta = event->pos() - m_lastPanPos;
        horizontalScrollBar()->setValue(horizontalScrollBar()->value() - delta.x());
        verticalScrollBar()->setValue(verticalScrollBar()->value() - delta.y());
        m_lastPanPos = event->pos();
        event->accept();
        return;
    }

    // ✅ 修复点：使用 buttons() 而不是 button()
    if (m_isInDrawingMode && (event->buttons() & Qt::LeftButton)) {
        m_toolManager->mouseMove(mapToScene(event->pos()));
        viewport()->update();  // 强制立即更新视口
        event->accept();
        return;
    }

    QGraphicsView::mouseMoveEvent(event);
}

void CanvasView::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::MiddleButton ||
        (event->button() == Qt::LeftButton && event->modifiers() == Qt::ShiftModifier)) {
        m_isPanning = false;
        setCursor(Qt::ArrowCursor);
        event->accept();
        return;
    }

    if (m_isInDrawingMode && event->button() == Qt::LeftButton) {
        m_toolManager->mouseRelease(mapToScene(event->pos()));
        event->accept();
        return;
    }

    QGraphicsView::mouseReleaseEvent(event);
}
