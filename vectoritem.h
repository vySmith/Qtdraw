#ifndef VECTORITEM_H
#define VECTORITEM_H

#include <QGraphicsObject>
#include <QUuid>
class VectorItem : public QGraphicsObject
{
    Q_OBJECT
    Q_PROPERTY(QColor fillColor READ fillColor WRITE setFillColor NOTIFY fillColorChanged)
    Q_PROPERTY(QColor strokeColor READ strokeColor WRITE setStrokeColor NOTIFY strokeColorChanged)
    Q_PROPERTY(qreal strokeWidth READ strokeWidth WRITE setStrokeWidth NOTIFY strokeWidthChanged)

public:
//    // 返回图形类型的字符串，例如 "rect", "line", "text"
//    virtual QString typeName() const = 0;

//    // 让图形把自己特有的属性写进 JSON
//    virtual void writeExternal(QJsonObject &obj) const = 0;

//    // 让图形从 JSON 读取自己特有的属性
//    virtual void readExternal(const QJsonObject &obj) = 0;

    virtual QVector<QPointF> getPorts() const { return {}; }

    explicit VectorItem(QGraphicsItem *parent = nullptr);


    QString uuid() const { return m_uuid; }
    void setUuid(const QString &id) { m_uuid = id; } // 用于读取 JSON 时恢复身份证
    virtual QRectF boundingRect() const override = 0;
    virtual void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget = nullptr) override = 0;

    // 属性接口
    QColor fillColor() const { return m_fillColor; }
    void setFillColor(const QColor &color);

    QColor strokeColor() const { return m_strokeColor; }
    void setStrokeColor(const QColor &color);

    qreal strokeWidth() const { return m_strokeWidth; }
    void setStrokeWidth(qreal width);

signals:
    void fillColorChanged();
    void strokeColorChanged();
    void strokeWidthChanged();
    // ... 原有的信号 ...
    void itemMoved(); // 新增：当图形移动时发出

protected:
    QColor m_fillColor = Qt::transparent;
    QColor m_strokeColor = Qt::black;
    qreal m_strokeWidth = 2.0;
    QString m_uuid;
    QPointF m_pressPos;
    bool m_isMoving = false;

    // 重写鼠标事件以捕获拖拽开始和结束
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent *event) override;
     //void mouseMoveEvent(QGraphicsSceneMouseEvent *event);
    QVariant itemChange(GraphicsItemChange change, const QVariant &value) override;
};

#endif // VECTORITEM_H
