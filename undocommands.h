// undocommands.h
#ifndef UNDOCOMMANDS_H
#define UNDOCOMMANDS_H

#include <QUndoCommand>
#include <QGraphicsItem>
#include <QVariant>
#include "vectoritem.h"
#include<vectordocument.h>
// 命令1：添加图形
class VectorDocument;

class AddItemCommand : public QUndoCommand
{
public:
    AddItemCommand(VectorDocument *doc, QGraphicsItem *item, QUndoCommand *parent = nullptr);
    void undo() override;
    void redo() override;

private:
    VectorDocument *m_doc;
    QGraphicsItem *m_item;
    bool m_firstRedo = true; // 首次 redo 不执行（因为 item 已在 scene 中）
};

// 命令2：设置属性（通用）
class SetPropertyCommand : public QUndoCommand
{
public:
    SetPropertyCommand(VectorItem *item,
                      const char *property,
                      const QVariant &newValue,
                      QUndoCommand *parent = nullptr);

    void undo() override;
    void redo() override;

private:
    VectorItem *m_item;
    QByteArray m_property;
    QVariant m_oldValue;
    QVariant m_newValue;
};



// 命令3：几何变换（移动/缩放）
class GeometryChangeCommand : public QUndoCommand
{
public:
    GeometryChangeCommand(QGraphicsItem *item,
                          const QPointF &oldPos,
                          const QPointF &newPos,
                          bool mergeable,
                          QUndoCommand *parent = nullptr);

    void undo() override;
    void redo() override;
    bool mergeWith(const QUndoCommand *other) override; // 可选：合并微小的连续移动
    int id() const override; // 用于 mergeWith

private:
    QGraphicsItem *m_item;
    QPointF m_oldPos;
    QPointF m_newPos;
    bool m_ergeable;
};


// 命令4：删除图形（支持多选）
class RemoveItemCommand : public QUndoCommand
{
public:
    RemoveItemCommand(VectorDocument *doc, const QList<QGraphicsItem*> &items, QUndoCommand *parent = nullptr);
    void undo() override;
    void redo() override;

private:
    VectorDocument *m_doc;
    QList<QGraphicsItem*> m_items;
};


#endif // UNDOCOMMANDS_H
