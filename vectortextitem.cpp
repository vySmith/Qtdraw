#include "vectortextitem.h"
#include "vectordocument.h"
#include "undocommands.h"
#include <QPainter>
#include <QStyleOptionGraphicsItem>
#include <QTextDocument>
#include <QGraphicsScene>

// ================= TextEditorItem 实现 =================
TextEditorItem::TextEditorItem(QGraphicsItem *parent) : QGraphicsTextItem(parent) {}

void TextEditorItem::focusOutEvent(QFocusEvent *event) {
    QGraphicsTextItem::focusOutEvent(event);
    // 当失去焦点时，发射编辑完成信号
    emit editingFinished(toPlainText());
}

// ================= VectorTextItem 实现 =================
VectorTextItem::VectorTextItem(const QRectF &rect, QGraphicsItem *parent)
    : VectorItem(parent), m_rect(rect)
{
    setFlags(QGraphicsItem::ItemIsSelectable | QGraphicsItem::ItemIsMovable);
    m_font = QFont("Arial", 14);
    setPos(m_rect.topLeft());
    m_rect.moveTopLeft(QPointF(0, 0));
}

// ... 这里保留你之前的 setText, setFontFamily, setFontSize, setRect ...
void VectorTextItem::setText(const QString &text) {
    if (m_text != text) { m_text = text; update(); emit textChanged(); }
}
void VectorTextItem::setFontFamily(const QString &family) {
    if (m_font.family() != family) { m_font.setFamily(family); prepareGeometryChange(); update(); }
}
void VectorTextItem::setFontSize(int size) {
    if (m_font.pointSize() != size) { m_font.setPointSize(size); prepareGeometryChange(); update(); }
}
void VectorTextItem::setRect(const QRectF &rect) {
    if (m_rect != rect) { prepareGeometryChange(); m_rect = rect; update(); }
}

QRectF VectorTextItem::boundingRect() const {
    return m_rect.adjusted(-2, -2, 2, 2);
}

// ===== 核心：启动编辑模式 =====
void VectorTextItem::startEditing()
{
    if (m_isEditing) return;
    m_isEditing = true;

    m_editor = new TextEditorItem(this);
    m_editor->setFont(m_font);
    m_editor->setDefaultTextColor(m_strokeColor);
    m_editor->setTextWidth(m_rect.width());

    // 取消 QGraphicsTextItem 默认的边距，使其与我们画的文本完全重合
    m_editor->document()->setDocumentMargin(0);
    m_editor->setPos(0, 0);
    m_editor->setPlainText(m_text);

    // 开启文本编辑交互，并让它获取键盘焦点
    m_editor->setTextInteractionFlags(Qt::TextEditorInteraction);
    m_editor->setFocus();

    connect(m_editor, &TextEditorItem::editingFinished, this, &VectorTextItem::onEditingFinished);

    update(); // 触发重绘，隐藏静态文字
}

// ===== 核心：编辑完成，提交撤销栈 =====
void VectorTextItem::onEditingFinished(const QString &newText)
{
    m_isEditing = false;

    // 清理临时编辑器
    m_editor->deleteLater();
    m_editor = nullptr;

    // 如果文字发生了改变，生成一个属性修改命令放入撤销栈
    if (m_text != newText) {
        auto doc = qobject_cast<VectorDocument*>(scene()->parent());
        if (doc) {
            doc->undoStack()->push(new SetPropertyCommand(this, "text", newText));
        } else {
            setText(newText); // 降级备用
        }
    }

    // 如果框是空的，你可以选择保留空框，或者删除它 (这里保留，防止撤销逻辑混乱)
    update();
}

// 双击唤醒编辑
void VectorTextItem::mouseDoubleClickEvent(QGraphicsSceneMouseEvent *event)
{
    startEditing();
    QGraphicsItem::mouseDoubleClickEvent(event); // 传递给基类
}

void VectorTextItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(widget);

    // 如果正在编辑，只画虚线框，【不画静态文字】，避免重影！
    if (m_isEditing) {
        QPen highlightPen(Qt::blue, 1, Qt::DashLine);
        highlightPen.setCosmetic(true);
        painter->setPen(highlightPen);
        painter->setBrush(Qt::NoBrush);
        painter->drawRect(m_rect);
        return;
    }

    painter->setFont(m_font);
    painter->setPen(m_strokeColor);
    painter->drawText(m_rect, Qt::AlignLeft | Qt::AlignTop | Qt::TextWordWrap, m_text);

    if (option->state & QStyle::State_Selected) {
        QPen highlightPen(Qt::blue, 1, Qt::DashLine);
        highlightPen.setCosmetic(true);
        painter->setPen(highlightPen);
        painter->setBrush(Qt::NoBrush);
        painter->drawRect(m_rect);
    }
}
