// undocommands.cpp
#include "undocommands.h"


// ===== AddItemCommand =====
AddItemCommand::AddItemCommand(VectorDocument *doc, QGraphicsItem *item, QUndoCommand *parent)
    : QUndoCommand("添加图形", parent)
    , m_doc(doc)
    , m_item(item)
{
    // 首次创建时 item 已加入 scene（由工具完成），所以首次 redo 跳过
}

void AddItemCommand::undo()
{
    m_doc->scene()->removeItem(m_item);
}

void AddItemCommand::redo()
{
    if (m_firstRedo) {
        m_firstRedo = false;
        return; // 绘制时已添加，无需重复
    }
    m_doc->scene()->addItem(m_item);
}

// ===== SetPropertyCommand =====
SetPropertyCommand::SetPropertyCommand(VectorItem *item,
                                       const char *property,
                                       const QVariant &newValue,
                                       QUndoCommand *parent)
    : QUndoCommand(QString("修改%1").arg(property), parent)
    , m_item(item)
    , m_property(property)
    , m_newValue(newValue)
{
    // 记录旧值
    m_oldValue = item->property(property);
}

void SetPropertyCommand::undo()
{
    m_item->setProperty(m_property, m_oldValue);
}

void SetPropertyCommand::redo()
{
    m_item->setProperty(m_property, m_newValue);
}



// ===== GeometryChangeCommand =====
GeometryChangeCommand::GeometryChangeCommand(QGraphicsItem *item,
                                             const QPointF &oldPos,
                                             const QPointF &newPos,
                                              bool mergeable,
                                             QUndoCommand *parent)
    : QUndoCommand(QStringLiteral("移动图形"), parent)
    , m_item(item)
    , m_oldPos(oldPos)
    , m_newPos(newPos)
    , m_ergeable(mergeable)
{
}

void GeometryChangeCommand::undo()
{
    m_item->setPos(m_oldPos);
}

void GeometryChangeCommand::redo()
{
    m_item->setPos(m_newPos);
}

// 可选：实现 mergeWith 防止撤销栈过长，这里简化处理暂不实现
//bool GeometryChangeCommand::mergeWith(const QUndoCommand *other) { return false; }
//int GeometryChangeCommand::id() const { return 1001; }



int GeometryChangeCommand::id() const
{
    // 返回一个唯一的 ID，用于标识这是“几何变换”类型的命令
    return 1001;
}

bool GeometryChangeCommand::mergeWith(const QUndoCommand *other)
{
    if (!m_ergeable)
           return false;

    // 1. 检查 ID 是否匹配（虽然 QUndoStack 会预先检查，但防御性编程是个好习惯）
    if (other->id() != id())
        return false;

    // 2. 安全类型转换
    const GeometryChangeCommand *cmd = static_cast<const GeometryChangeCommand*>(other);

    // 3. 检查是否是同一个 Item
    if (m_item != cmd->m_item)
        return false;

    // 4. 连续性检查 (非常重要)
    // 只有当 "新命令的起点" == "旧命令的终点" 时才合并。
    // 这适用于：
    //   a) 键盘微调 (按一下右箭头移 1px，再按一下移 1px，应该合并为移 2px)
    //   b) 属性面板连续数值变更
    // 注意：QPointF 的比较对于浮点数通常需要模糊比较，但在这种赋值传递的场景下，
    // 直接比较通常是有效的，因为点是直接传递的。
    if (m_newPos != cmd->m_oldPos)
        return false;

    // 5. 执行合并：更新当前命令的“最终位置”
    m_newPos = cmd->m_newPos;

    // 返回 true 告诉 UndoStack 合并成功，它会删除传入的 'other' 命令
    return true;
}


// ===== RemoveItemCommand =====
RemoveItemCommand::RemoveItemCommand(VectorDocument *doc, const QList<QGraphicsItem*> &items, QUndoCommand *parent)
    : QUndoCommand(QStringLiteral("删除图形"), parent)
    , m_doc(doc)
    , m_items(items)
{
}

void RemoveItemCommand::undo()
{
    // 撤销删除：把图元重新加回场景，并恢复选中状态
    for (auto item : m_items) {
        m_doc->scene()->addItem(item);
        item->setSelected(true);
    }
}

void RemoveItemCommand::redo()
{
    // 执行删除：从场景中移除
    for (auto item : m_items) {
        m_doc->scene()->removeItem(item);
    }
}
