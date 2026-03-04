#include "abstracttool.h"
#include "vectorrectitem.h" // 借用矩形作为拖拽时的预览

class TextTool : public AbstractTool
{
    Q_OBJECT
public:
    explicit TextTool(VectorDocument *document, QObject *parent = nullptr);
    ~TextTool() override;

    void mousePress(const QPointF &pos) override;
    void mouseMove(const QPointF &pos) override;
    void mouseRelease(const QPointF &pos) override;

private:
    QPointF m_startPos;
    VectorRectItem *m_tempRect = nullptr; // 拖拽时的虚线预览框
};
