#include "vectordocument.h"
#include <QJsonDocument>
#include <QJsonObject>
#include<QJsonArray>
#include<vectorrectitem.h>
#include<vectorlineitem.h>
#include<QDebug>
#include<vectorpathitem.h>
#include <QBuffer>
#include "vectorimageitem.h"
#include "vectortextitem.h"

VectorDocument::VectorDocument(QObject *parent)
    : QObject(parent)
{
    m_scene = new QGraphicsScene(this);
    m_scene->setItemIndexMethod(QGraphicsScene::NoIndex);
    m_undoStack=new QUndoStack(this);
    connect(m_undoStack, &QUndoStack::indexChanged, this, &VectorDocument::onUndoStackChanged);
}

QGraphicsScene *VectorDocument::scene() const
{
    return m_scene;
}

void VectorDocument::addItem(QGraphicsItem *item)
{
    m_scene->addItem(item);
}

void VectorDocument::removeItem(QGraphicsItem *item)
{
    m_scene->removeItem(item);
}

void VectorDocument::clear()
{
    m_scene->clear();
    m_undoStack->clear();
    emit modifiedChanged(false);
}

QJsonDocument VectorDocument::toJson() const
{
    QJsonArray itemsArray;
    for (auto item : m_scene->items()) {
        if (auto rectItem = dynamic_cast<VectorRectItem*>(item)) {
            QJsonObject obj;
            obj["type"] = "rect";
            obj["x"] = rectItem->pos().x();
            obj["y"] = rectItem->pos().y();
            obj["width"] = rectItem->rect().width();
            obj["height"] = rectItem->rect().height();
            obj["fill"] = rectItem->fillColor().name(QColor::HexArgb);
            obj["stroke"] = rectItem->strokeColor().name(QColor::HexArgb);
            obj["strokeWidth"] = rectItem->strokeWidth();
            obj["id"] = rectItem->uuid(); // <--- 保存身份证号
            itemsArray.append(obj);
        }else if (auto lineItem = dynamic_cast<VectorLineItem*>(item)) {
            QJsonObject obj;
            obj["type"] = "line";
            obj["x1"] = lineItem->startPoint().x();
            obj["y1"] = lineItem->startPoint().y();
            obj["x2"] = lineItem->endPoint().x();
            obj["y2"] = lineItem->endPoint().y();
            obj["stroke"] = lineItem->strokeColor().name(QColor::HexArgb);
            obj["strokeWidth"] = lineItem->strokeWidth();
            obj["penStyle"] = static_cast<int>(lineItem->penStyle());
            obj["startArrow"] = lineItem->hasStartArrow();
            obj["endArrow"] = lineItem->hasEndArrow();

            obj["id"] = lineItem->uuid(); // <--- 线条自己也有身份证



            // 新增：保存连接关系
             if (lineItem->startNode()) {
                obj["startNodeId"] = lineItem->startNode()->uuid();
                 obj["startPortIndex"] = lineItem->startPortIndex();
                     }
             if (lineItem->endNode()) {
                obj["endNodeId"] = lineItem->endNode()->uuid();
                 obj["endPortIndex"] = lineItem->endPortIndex();
                   }

            itemsArray.append(obj);
        }else if (auto pathItem = dynamic_cast<VectorPathItem*>(item)) {
            QJsonObject obj;
            obj["type"] = "path";
            obj["stroke"] = pathItem->strokeColor().name(QColor::HexArgb);
            obj["strokeWidth"] = pathItem->strokeWidth();

            // 保存路径点
            QJsonArray pointsArr;
            QPainterPath p = pathItem->path();
            for (int i = 0; i < p.elementCount(); ++i) {
                const QPainterPath::Element &e = p.elementAt(i);
                QJsonObject pObj;
                pObj["x"] = e.x;
                pObj["y"] = e.y;
                // 0 = MoveTo, 1 = LineTo (QPainterPath::ElementType)
                pObj["type"] = static_cast<int>(e.type);
                pointsArr.append(pObj);
            }
            obj["points"] = pointsArr;

            itemsArray.append(obj);
        }else if (auto imageItem = dynamic_cast<VectorImageItem*>(item)) {
            QJsonObject obj;
            obj["type"] = "image";
            obj["x"] = imageItem->pos().x();
            obj["y"] = imageItem->pos().y();

            // 图片转 Base64 字符串
            QByteArray byteArray;
            QBuffer buffer(&byteArray);
            buffer.open(QIODevice::WriteOnly);
            imageItem->pixmap().save(&buffer, "PNG"); // 统一保存为PNG以支持透明通道

            obj["data"] = QString::fromLatin1(byteArray.toBase64());

            itemsArray.append(obj);
        }else if (auto textItem = dynamic_cast<VectorTextItem*>(item)) {
            QJsonObject obj;
                obj["type"] = "text";

                // 1. 坐标与颜色
                obj["x"] = textItem->pos().x();
                obj["y"] = textItem->pos().y();
                obj["stroke"] = textItem->strokeColor().name(QColor::HexArgb); // 文本颜色

                // 2. 文本内容
                obj["text"] = textItem->text();

                // 3. 边界框尺寸 (不需要保存x, y，因为已经在 item->pos() 记录了)
                obj["width"] = textItem->rect().width();
                obj["height"] = textItem->rect().height();

                // 4. 字体属性
                obj["fontFamily"] = textItem->fontFamily();
                obj["fontSize"] = textItem->fontSize();

                itemsArray.append(obj);
        }
    }

    QJsonObject root;
    root["version"] = 1;
    root["items"] = itemsArray;
    return QJsonDocument(root);
}

bool VectorDocument::fromJson(const QJsonDocument &doc)
{
    if (!doc.isObject()) return false;

    clear(); // 先清空

    auto root = doc.object();
    if (root["version"].toInt() != 1) {
        qWarning() << "Unsupported file version";
        return false;
    }

    // 用于“认亲”的登记册：记录所有加载出来的图元 [UUID -> 图元指针]
    QMap<QString, VectorItem*> itemMap;
    // 记录所有线条及其 JSON 数据，留到第二遍处理
    QList<QPair<VectorLineItem*, QJsonObject>> linesToConnect;

    auto itemsArray = root["items"].toArray();
    for (const auto &itemVal : itemsArray) {
        auto obj = itemVal.toObject();
        QString id = obj["id"].toString();
        if (obj["type"].toString() == "rect") {
            QRectF rect(obj["x"].toDouble(), obj["y"].toDouble(),
                        obj["width"].toDouble(), obj["height"].toDouble());
            auto item = new VectorRectItem(rect, nullptr);
            item->setFillColor(QColor(obj["fill"].toString()));
            item->setStrokeColor(QColor(obj["stroke"].toString()));
            item->setStrokeWidth(obj["strokeWidth"].toDouble());

            item->setUuid(id); // 恢复身份证

            itemMap.insert(id, item); // 登记在册
            m_scene->addItem(item);
        }else if (obj["type"].toString() == "line") {
            QLineF line(obj["x1"].toDouble(), obj["y1"].toDouble(),
                        obj["x2"].toDouble(), obj["y2"].toDouble());
            auto item = new VectorLineItem(line, nullptr);
            item->setStrokeColor(QColor(obj["stroke"].toString()));
            item->setStrokeWidth(obj["strokeWidth"].toDouble());
            item->setPenStyle(static_cast<Qt::PenStyle>(obj["penStyle"].toInt()));
            item->setHasStartArrow(obj["startArrow"].toBool());
            item->setHasEndArrow(obj["endArrow"].toBool());

            itemMap.insert(id, item);
            // 将线条和它的专属 JSON 存起来，一会儿再连线
            linesToConnect.append(qMakePair(item, obj));
            m_scene->addItem(item);
        }else if (obj["type"].toString() == "path") {
            QPainterPath path;
            QJsonArray pointsArr = obj["points"].toArray();

            for (const auto &pVal : pointsArr) {
                QJsonObject pObj = pVal.toObject();
                double x = pObj["x"].toDouble();
                double y = pObj["y"].toDouble();
                int type = pObj["type"].toInt();

                if (type == QPainterPath::MoveToElement) {
                    path.moveTo(x, y);
                } else if (type == QPainterPath::LineToElement) {
                    path.lineTo(x, y);
                }
            }

            auto item = new VectorPathItem(path, nullptr);
            item->setStrokeColor(QColor(obj["stroke"].toString()));
            item->setStrokeWidth(obj["strokeWidth"].toDouble());
            m_scene->addItem(item);
        }else if (obj["type"].toString() == "image") {
            // 从 Base64 恢复为 QPixmap
            QString base64Str = obj["data"].toString();
            QByteArray byteArray = QByteArray::fromBase64(base64Str.toLatin1());

            QPixmap pixmap;
            pixmap.loadFromData(byteArray, "PNG");

            auto item = new VectorImageItem(pixmap);
            item->setPos(obj["x"].toDouble(), obj["y"].toDouble());

            m_scene->addItem(item);
        }else if (obj["type"].toString() == "text") {
            // 1. 构建边界框 (基于宽和高，左上角固定为 0,0)
               double width = obj["width"].toDouble();
               double height = obj["height"].toDouble();
               QRectF rect(0, 0, width, height);

               // 2. 创建文本图元
               auto item = new VectorTextItem(rect);

               // 3. 恢复文本和属性
               item->setText(obj["text"].toString());

               if (obj.contains("fontFamily")) {
                   item->setFontFamily(obj["fontFamily"].toString());
               }
               if (obj.contains("fontSize")) {
                   item->setFontSize(obj["fontSize"].toInt());
               }

               // 4. 恢复坐标和颜色
               item->setPos(obj["x"].toDouble(), obj["y"].toDouble());
               item->setStrokeColor(QColor(obj["stroke"].toString()));

               m_scene->addItem(item);
        }
    }

    // ================= 第二遍：恢复连线关系 =================
        for (auto pair : linesToConnect) {
            VectorLineItem *line = pair.first;
            QJsonObject obj = pair.second;

            // 寻找起点绑定的图形
            if (obj.contains("startNodeId")) {
                QString startId = obj["startNodeId"].toString();
                if (itemMap.contains(startId)) {
                    line->setStartNode(itemMap[startId], obj["startPortIndex"].toInt());
                }
            }

            // 寻找终点绑定的图形
            if (obj.contains("endNodeId")) {
                QString endId = obj["endNodeId"].toString();
                if (itemMap.contains(endId)) {
                    line->setEndNode(itemMap[endId], obj["endPortIndex"].toInt());
                }
            }
        }

    m_undoStack->clear(); // 新加载的文件视为干净状态
    emit modifiedChanged(false);
    return true;
}


void VectorDocument::onUndoStackChanged()
{
    // 判断是否“已修改”：只要撤销栈的当前索引不是 0（初始状态），就算修改过
    bool isModified = (m_undoStack->index() != 0);

    // 只有状态变化时才 emit，避免冗余信号
    if (isModified != m_isModified) {
        m_isModified = isModified;
        emit modifiedChanged(m_isModified);
    }
}
