// tools/linetool.h
#ifndef LINETOOL_H
#define LINETOOL_H

#include "abstracttool.h"

class VectorLineItem;

class LineTool : public AbstractTool
{
    Q_OBJECT
public:
    explicit LineTool(VectorDocument *document, QObject *parent = nullptr);
    ~LineTool() override;

protected:
    void mousePress(const QPointF &pos) override;
    void mouseMove(const QPointF &pos) override;
    void mouseRelease(const QPointF &pos) override;

private:
    QPointF m_startPos;
    VectorLineItem *m_tempLine = nullptr;
};

#endif // LINETOOL_H
