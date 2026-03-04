#ifndef VECTORTEXTITEM_H
#define VECTORTEXTITEM_H

#include "vectoritem.h"
#include <QFont>
#include <QString>
#include <QGraphicsTextItem> // 新增

// 内部使用的临时编辑器类
class TextEditorItem : public QGraphicsTextItem
{
    Q_OBJECT
public:
    explicit TextEditorItem(QGraphicsItem *parent = nullptr);
signals:
    void editingFinished(const QString &text);
protected:
    void focusOutEvent(QFocusEvent *event) override;
};

// 你的 VectorTextItem 类
class VectorTextItem : public VectorItem
{
    Q_OBJECT
    Q_PROPERTY(QString text READ text WRITE setText NOTIFY textChanged)
    Q_PROPERTY(QString fontFamily READ fontFamily WRITE setFontFamily)
    Q_PROPERTY(int fontSize READ fontSize WRITE setFontSize)
    Q_PROPERTY(QRectF rect READ rect WRITE setRect)

public:
    explicit VectorTextItem(const QRectF &rect = QRectF(), QGraphicsItem *parent = nullptr);

    QString text() const { return m_text; }
    void setText(const QString &text);

    QString fontFamily() const { return m_font.family(); }
    void setFontFamily(const QString &family);

    int fontSize() const { return m_font.pointSize(); }
    void setFontSize(int size);

    QRectF rect() const { return m_rect; }
    void setRect(const QRectF &rect);

    // 新增：唤醒编辑模式
    void startEditing();

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget = nullptr) override;

protected:
    // 新增：双击事件
    void mouseDoubleClickEvent(QGraphicsSceneMouseEvent *event) override;

signals:
    void textChanged();

private slots:
    // 新增：编辑完成的回调
    void onEditingFinished(const QString &newText);

private:
    QString m_text;
    QFont m_font;
    QRectF m_rect;

    // 编辑状态控制
    bool m_isEditing = false;
    TextEditorItem *m_editor = nullptr;
};

#endif // VECTORTEXTITEM_H
