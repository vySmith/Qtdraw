#ifndef FREEHANDTOOL_H
#define FREEHANDTOOL_H

#include "abstracttool.h"
#include<QPainterPath>

class VectorPathItem;

class FreehandTool : public AbstractTool
{
    Q_OBJECT
public:
    explicit FreehandTool(VectorDocument *document, QObject *parent = nullptr);
    ~FreehandTool() override;

protected:
    void mousePress(const QPointF &pos) override;
    void mouseMove(const QPointF &pos) override;
    void mouseRelease(const QPointF &pos) override;

private:
    VectorPathItem *m_tempItem = nullptr;
    QPainterPath m_currentPath;
};

#endif // FREEHANDTOOL_H
