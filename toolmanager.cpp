#include "toolmanager.h"
#include "abstracttool.h"
#include "selecttool.h"
#include "rectangletool.h"
#include "linetool.h"
#include"freehandtool.h"
#include "texttool.h"

ToolManager::ToolManager(VectorDocument *document, QObject *parent)
    : QObject(parent), m_document(document), m_currentTool(nullptr)
{
    m_tools[Select] = new SelectTool(document, this);
    m_tools[Rectangle] = new RectangleTool(document, this);
    m_tools[Line]=new LineTool(document,this);
    m_tools[Freehand] = new FreehandTool(document, this);
    m_tools[Text] = new TextTool(document, this);
    setCurrentTool(Select);
    emit currentToolChanged(Select); // 初始化信号
}

void ToolManager::setCurrentTool(ToolType type)
{
    m_currentTool = m_tools[type];
     emit currentToolChanged(type);
}

void ToolManager::mousePress(const QPointF &pos)
{
    if (m_currentTool) m_currentTool->mousePress(pos);
}

void ToolManager::mouseMove(const QPointF &pos)
{
    if (m_currentTool) m_currentTool->mouseMove(pos);
}

void ToolManager::mouseRelease(const QPointF &pos)
{
    if (m_currentTool) m_currentTool->mouseRelease(pos);
}
