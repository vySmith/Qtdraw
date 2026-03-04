#ifndef SELECTTOOL_H
#define SELECTTOOL_H

#include "abstracttool.h"

class SelectTool : public AbstractTool
{
    Q_OBJECT

public:
    explicit SelectTool(VectorDocument *document, QObject *parent = nullptr);

    void mousePress(const QPointF &pos) override;
    void mouseMove(const QPointF &pos) override;
    void mouseRelease(const QPointF &pos) override;
};

#endif // SELECTTOOL_H
