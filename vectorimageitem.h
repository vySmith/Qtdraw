#ifndef VECTORIMAGEITEM_H
#define VECTORIMAGEITEM_H

#include "vectoritem.h"
#include <QPixmap>

class VectorImageItem : public VectorItem
{
    Q_OBJECT
    Q_PROPERTY(QPixmap pixmap READ pixmap WRITE setPixmap NOTIFY pixmapChanged)

public:
    explicit VectorImageItem(const QPixmap &pixmap = QPixmap(), QGraphicsItem *parent = nullptr);

    QPixmap pixmap() const { return m_pixmap; }
    void setPixmap(const QPixmap &pixmap);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget = nullptr) override;

signals:
    void pixmapChanged();

private:
    QPixmap m_pixmap;
};

#endif // VECTORIMAGEITEM_H
