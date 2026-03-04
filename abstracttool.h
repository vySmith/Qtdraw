#ifndef ABSTRACTTOOL_H
#define ABSTRACTTOOL_H

#include <QObject>
#include <QPointF>

class VectorDocument;

class AbstractTool : public QObject
{
    Q_OBJECT

public:
    explicit AbstractTool(VectorDocument *document, QObject *parent = nullptr);
    virtual ~AbstractTool() = default;

    virtual void mousePress(const QPointF &pos) = 0;
    virtual void mouseMove(const QPointF &pos) = 0;
    virtual void mouseRelease(const QPointF &pos) = 0;

protected:
    VectorDocument *m_document;
};

#endif // ABSTRACTTOOL_H
