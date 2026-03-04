#ifndef TOOLMANAGER_H
#define TOOLMANAGER_H

#include <QObject>
#include <QMap>

class AbstractTool;
class VectorDocument;

class ToolManager : public QObject
{
    Q_OBJECT

public:
    enum ToolType {
        Select,
        Rectangle,
        Line,
        Freehand,
        Text
    };

    explicit ToolManager(VectorDocument *document, QObject *parent = nullptr);
    void setCurrentTool(ToolType type);
    void mousePress(const QPointF &pos);
    void mouseMove(const QPointF &pos);
    void mouseRelease(const QPointF &pos);

signals:
    // ✅ 新增信号：当工具切换时发出
    void currentToolChanged(ToolType type);

private:
    VectorDocument *m_document;
    AbstractTool *m_currentTool;
    QMap<ToolType, AbstractTool*> m_tools;
};

#endif // TOOLMANAGER_H
