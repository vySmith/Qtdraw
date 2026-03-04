#ifndef CANVASVIEW_H
#define CANVASVIEW_H

#include <QGraphicsView>
class ToolManager; // 前向声明

class CanvasView : public QGraphicsView
{
    Q_OBJECT

public:
    explicit CanvasView(QWidget *parent = nullptr);
    explicit CanvasView(QGraphicsScene *scene, QWidget *parent = nullptr);
    void setToolManager(ToolManager *manager);

protected:
    void wheelEvent(QWheelEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    bool m_isPanning = false;
    QPoint m_lastPanPos;
    bool m_isInDrawingMode = false;

    ToolManager *m_toolManager = nullptr;
};

#endif // CANVASVIEW_H
