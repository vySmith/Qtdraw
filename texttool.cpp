#include "texttool.h"
#include "vectortextitem.h"
#include "vectordocument.h"
#include "undocommands.h"
#include <QInputDialog>

TextTool::TextTool(VectorDocument *document, QObject *parent)
    : AbstractTool(document, parent) {}

TextTool::~TextTool() {
    if (m_tempRect && m_document) {
        m_document->scene()->removeItem(m_tempRect);
        delete m_tempRect;
    }
}

void TextTool::mousePress(const QPointF &pos) {
    m_startPos = pos;
    // 创建一个透明的、蓝色虚线的矩形用来预览
    m_tempRect = new VectorRectItem(QRectF(pos, pos));
    m_tempRect->setStrokeColor(Qt::blue);
    m_tempRect->setStrokeWidth(1);
    // 这里如果你的线型属性支持，可以设为虚线
    m_document->scene()->addItem(m_tempRect);
}

void TextTool::mouseMove(const QPointF &pos) {
    if (m_tempRect) {
        m_tempRect->setRect(QRectF(m_startPos, pos).normalized());
    }
}

void TextTool::mouseRelease(const QPointF &pos) {
    if (!m_tempRect) return;

    QRectF finalRect = QRectF(m_startPos, pos).normalized();

    m_document->scene()->removeItem(m_tempRect);
    delete m_tempRect;
    m_tempRect = nullptr;

    if (finalRect.width() < 50 || finalRect.height() < 30) {
        finalRect.setWidth(200);
        finalRect.setHeight(100);
    }

    // 1. 创建文本图元 (默认内容为空)
    auto *textItem = new VectorTextItem(finalRect);
    textItem->setStrokeColor(Qt::black);

    // 2. 先加入场景
    m_document->scene()->addItem(textItem);

    // 3. 将“添加图元”的动作推入撤销栈
    auto cmd = new AddItemCommand(m_document, textItem);
    m_document->undoStack()->push(cmd);

    // 4. 清理画布选中状态，专门选中这个新文本框，并立刻进入打字模式！
    m_document->scene()->clearSelection();
    textItem->setSelected(true);
    textItem->startEditing(); // <--- 丝滑体验的关键
}
