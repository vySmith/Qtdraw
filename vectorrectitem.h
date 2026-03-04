#ifndef VECTORRECTITEM_H
#define VECTORRECTITEM_H

#include "vectoritem.h"

class VectorRectItem : public VectorItem
{
    Q_OBJECT
    Q_PROPERTY(QRectF rect READ rect WRITE setRect NOTIFY rectChanged)

public:
    explicit VectorRectItem(const QRectF &rect = QRectF(), QGraphicsItem *parent = nullptr);

    QRectF rect() const { return m_rect; }
    void setRect(const QRectF &rect);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget = nullptr) override;

    QVector<QPointF> getPorts() const;

//    QString typeName() const override { return "rect"; }
//    void writeExternal(QJsonObject &obj) const override;
//    void readExternal(const QJsonObject &obj) override;

signals:
    void rectChanged();


private:
    QRectF m_rect;
};

#endif // VECTORRECTITEM_H
