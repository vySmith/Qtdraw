// items/vectorlineitem.h
#ifndef VECTORLINEITEM_H
#define VECTORLINEITEM_H

#include "vectoritem.h"
#include <QGraphicsLineItem>
#include"QGraphicsSceneMouseEvent"
#include<qgraphicsitem.h>
#include<QGraphicsLineItem>
class VectorLineItem : public VectorItem
{
    Q_OBJECT
    Q_PROPERTY(QPointF startPoint READ startPoint WRITE setStartPoint NOTIFY startPointChanged)
    Q_PROPERTY(QPointF endPoint READ endPoint WRITE setEndPoint NOTIFY endPointChanged)
    Q_PROPERTY(Qt::PenStyle penStyle READ penStyle WRITE setPenStyle NOTIFY penStyleChanged)
    Q_PROPERTY(bool hasStartArrow READ hasStartArrow WRITE setHasStartArrow NOTIFY hasStartArrowChanged)
    Q_PROPERTY(bool hasEndArrow READ hasEndArrow WRITE setHasEndArrow NOTIFY hasEndArrowChanged)

public:
    explicit VectorLineItem(const QLineF &line = QLineF(), QGraphicsItem *parent = nullptr);

    void setStartNode(VectorItem *node, int portIndex);
    void setEndNode(VectorItem *node, int portIndex);

    // 通用属性（来自 VectorItem）
    QColor strokeColor() const  { return m_strokeColor; }
    void setStrokeColor(const QColor &color) ;

    qreal strokeWidth() const  { return m_strokeWidth; }
    void setStrokeWidth(qreal width) ;

    // 线条特有属性
    QPointF startPoint() const;
    void setStartPoint(const QPointF &p);

    QPointF endPoint() const;
    void setEndPoint(const QPointF &p);

    Qt::PenStyle penStyle() const { return m_penStyle; }
    void setPenStyle(Qt::PenStyle style);

    bool hasStartArrow() const { return m_hasStartArrow; }
    void setHasStartArrow(bool has);

    bool hasEndArrow() const { return m_hasEndArrow; }
    void setHasEndArrow(bool has);

    QRectF boundingRect() const override;
    QPainterPath shape() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget = nullptr) override;

    VectorItem* startNode() const { return m_startNode; }
    int startPortIndex() const { return m_startPortIndex; }

    VectorItem* endNode() const { return m_endNode; }
     int endPortIndex() const { return m_endPortIndex; }
     // 拦截线条自身的属性变化事件
     QVariant itemChange(GraphicsItemChange change, const QVariant &value) override;


//     void mousePressEvent(QGraphicsSceneMouseEvent *event) override
//         {
//             if (event->button() == Qt::LeftButton) {
//                 m_userIsDragging = true;
//             }
//             // 正确写法
//                 VectorItem::mousePressEvent(event); // 或是你的基类
//         }

//         void mouseReleaseEvent(QGraphicsSceneMouseEvent *event) override
//         {
//             if (event->button() == Qt::LeftButton) {
//                 m_userIsDragging = false;
//             }
//             VectorItem::mouseReleaseEvent(event);
//         }


//         void VectorLineItem::mouseMoveEvent(QGraphicsSceneMouseEvent *event)
//         {
//             if (m_userIsDragging && (m_startNode || m_endNode)) {
//                 // 用户拖动时立刻断开连接
//                 if (m_startNode) setStartNode(nullptr, -1);
//                 if (m_endNode)   setEndNode(nullptr, -1);

//                 // 可选：改成虚线提示用户“已断开吸附”
//                 // setPen(QPen(Qt::gray, 1.5, Qt::DashLine));
//                 update();
//             }

//             VectorItem::mouseMoveEvent(event);
//         }

signals:
    void startPointChanged();
    void endPointChanged();
    void penStyleChanged();
    void hasStartArrowChanged();
    void hasEndArrowChanged();

private slots:
     void updateLineGeometry();

private:
    QPointF m_start;
    QPointF m_end;
    Qt::PenStyle m_penStyle = Qt::SolidLine;
    bool m_hasStartArrow = false;
    bool m_hasEndArrow = false;

    VectorItem *m_startNode = nullptr;
    int m_startPortIndex = -1;
    VectorItem *m_endNode = nullptr;
    int m_endPortIndex = -1;

    bool m_userIsDragging = false;   // 新增成员变量
};

#endif // VECTORLINEITEM_H
