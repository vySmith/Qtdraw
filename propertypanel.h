#ifndef PROPERTYPANEL_H
#define PROPERTYPANEL_H

#include <QWidget>
#include <QColor>
#include <QGraphicsScene>
#include <QList>

// ✅ 显式包含 QLabel 和 QPushButton 的头文件
#include <QLabel>
#include <QPushButton>
#include <QDoubleSpinBox>
#include<QComboBox>
#include<QCheckBox>
#include<QFontComboBox>
#include<QSpinBox>
class VectorItem;

class PropertyPanel : public QWidget
{
    Q_OBJECT

public:
    explicit PropertyPanel(QWidget *parent = nullptr);
    void setScene(QGraphicsScene *scene);

private slots:
    void onSelectionChanged();
    void onFillColorEdited(const QColor &color);
    void onStrokeColorEdited(const QColor &color);
    void onStrokeWidthEdited(double width);

    void onLineStyleChanged(int index);
    void onStartArrowToggled(bool checked);
    void onEndArrowToggled(bool checked);
    void applyLineArrowProperty(const char *prop, bool value);






private:
    void updatePanelFromSelection();
    void blockAllSignals(bool block);

    QGraphicsScene *m_scene = nullptr;

    // UI 指针
    QLabel *m_fillLabel = nullptr;
    QPushButton *m_fillButton = nullptr;
    QLabel *m_strokeLabel = nullptr;
    QPushButton *m_strokeButton = nullptr;
    QLabel *m_widthLabel = nullptr;
    QDoubleSpinBox *m_widthSpinBox = nullptr;

    // ... 其他 ...
    QComboBox *m_lineStyleCombo = nullptr;
    QCheckBox *m_startArrowCheck = nullptr;
    QCheckBox *m_endArrowCheck = nullptr;

    QFontComboBox *m_fontCombo;
    QSpinBox *m_fontSizeSpinBox;
};

#endif // PROPERTYPANEL_H
