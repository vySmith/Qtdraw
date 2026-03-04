#ifndef RECTANGLETEOOL_H
#define RECTANGLETEOOL_H

#include "abstracttool.h"
#include <QGraphicsRectItem>
#include "vectorrectitem.h" // 替代 #include <QGraphicsRectItem>

class RectangleTool : public AbstractTool
{
    Q_OBJECT

public:
    explicit RectangleTool(VectorDocument *document, QObject *parent = nullptr);
    ~RectangleTool();

    void mousePress(const QPointF &pos) override;
    void mouseMove(const QPointF &pos) override;
    void mouseRelease(const QPointF &pos) override;

private:
    //QGraphicsRectItem *m_tempRect;
    VectorRectItem *m_tempRect; // ← 类型变更
    QPointF m_startPos;
};

#endif // RECTANGLETEOOL_H
