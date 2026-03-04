#ifndef VECTORPATHITEM_H
#define VECTORPATHITEM_H

#include "vectoritem.h"
#include <QPainterPath>

class VectorPathItem : public VectorItem
{
    Q_OBJECT
    // 支持属性系统，便于未来扩展动画或撤销
    Q_PROPERTY(QPainterPath path READ path WRITE setPath NOTIFY pathChanged)

public:
    explicit VectorPathItem(const QPainterPath &path = QPainterPath(), QGraphicsItem *parent = nullptr);

    QPainterPath path() const { return m_path; }
    void setPath(const QPainterPath &path);

    // 重写虚函数
    QRectF boundingRect() const override;
    QPainterPath shape() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget = nullptr) override;

signals:
    void pathChanged();

private:
    QPainterPath m_path;
};

#endif // VECTORPATHITEM_H
