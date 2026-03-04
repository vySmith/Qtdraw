#ifndef VECTORDOCUMENT_H
#define VECTORDOCUMENT_H

#include <QObject>
#include <QGraphicsScene>
#include <QUndoStack> // ← 添加
#include <QJsonDocument>
#include <QJsonObject>

class VectorDocument : public QObject
{
    Q_OBJECT

public:
    explicit VectorDocument(QObject *parent = nullptr);
    QGraphicsScene* scene() const;
    QUndoStack* undoStack() const { return m_undoStack; } // ← 新增接口
    // 新增：序列化/反序列化
    QJsonDocument toJson() const;
    bool fromJson(const QJsonDocument &doc);

    void clear(); // 清空文档

    // 通用操作接口（后续扩展）
    void addItem(QGraphicsItem *item);
    void removeItem(QGraphicsItem *item);

private:
    QGraphicsScene *m_scene;
    QUndoStack     *m_undoStack = nullptr; // ← 新增

private slots:
    void onUndoStackChanged();

private:
    bool m_isModified = false;

signals:
    void modifiedChanged(bool modified);

};

#endif // VECTORDOCUMENT_H
