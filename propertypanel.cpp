#include "propertypanel.h"
#include "vectoritem.h" // 确保能访问 VectorItem
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QDoubleSpinBox>
#include <QColorDialog>
#include <QGraphicsItem>
#include <QStyle>
#include <QLabel>
#include <QPushButton>
#include <QDoubleSpinBox>
#include <QColorDialog>        // 因为用了 QColorDialog::getColor
#include <QPalette>            // 因为访问了 palette()
#include "undocommands.h" //
#include<vectorlineitem.h>
#include<QFormLayout>
#include<vectorrectitem.h>
#include<vectortextitem.h>
// 辅助函数：从颜色生成带预览的样式
static QString colorToStyleSheet(const QColor &color)
{
    return QString("background-color: %1; border: 1px solid #aaa;").arg(color.name());
}
PropertyPanel::PropertyPanel(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle(QStringLiteral("属性"));
    setFixedWidth(200);
    // 使用 QFormLayout 替代 QVBoxLayout
    auto layout = new QFormLayout(this);
    layout->setContentsMargins(10, 10, 10, 10);
    layout->setSpacing(8);
    layout->setLabelAlignment(Qt::AlignRight); // 可选：标签右对齐更美观
    // === 填充色 ===
    m_fillLabel = new QLabel(QStringLiteral("填充色:"));
    m_fillButton = new QPushButton();
    m_fillButton->setFixedHeight(24);
    connect(m_fillButton, &QPushButton::clicked, this, [this]() {
        QColor c = QColorDialog::getColor(
            m_fillButton->palette().color(QPalette::Button), this);
        if (c.isValid()) {
            onFillColorEdited(c);
        }
    });
    // === 描边色 ===
    m_strokeLabel = new QLabel(QStringLiteral("描边色:"));
    m_strokeButton = new QPushButton();
    m_strokeButton->setFixedHeight(24);
    connect(m_strokeButton, &QPushButton::clicked, this, [this]() {
        QColor c = QColorDialog::getColor(
            m_strokeButton->palette().color(QPalette::Button), this);
        if (c.isValid()) {
            onStrokeColorEdited(c);
        }
    });
    // === 线宽 ===
    m_widthLabel = new QLabel(QStringLiteral("线宽:"));
    m_widthSpinBox = new QDoubleSpinBox();
    m_widthSpinBox->setRange(0.1, 50);
    m_widthSpinBox->setSingleStep(0.5);
    connect(m_widthSpinBox, qOverload<double>(&QDoubleSpinBox::valueChanged),
            this, &PropertyPanel::onStrokeWidthEdited);
    // === 线条特有控件 ===
    m_lineStyleCombo = new QComboBox;
    m_lineStyleCombo->addItem(QStringLiteral("实线"), QVariant::fromValue(Qt::SolidLine));
    m_lineStyleCombo->addItem(QStringLiteral("虚线"), QVariant::fromValue(Qt::DashLine));
    m_lineStyleCombo->addItem(QStringLiteral("点线"), QVariant::fromValue(Qt::DotLine));
    m_lineStyleCombo->addItem(QStringLiteral("点划线"), QVariant::fromValue(Qt::DashDotLine));
    m_lineStyleCombo->addItem(QStringLiteral("双点划线"), QVariant::fromValue(Qt::DashDotDotLine));
    connect(m_lineStyleCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &PropertyPanel::onLineStyleChanged);
    m_startArrowCheck = new QCheckBox(QStringLiteral("起始箭头"));
    m_endArrowCheck = new QCheckBox(QStringLiteral("结束箭头"));
    connect(m_startArrowCheck, &QCheckBox::toggled, this, &PropertyPanel::onStartArrowToggled);
    connect(m_endArrowCheck, &QCheckBox::toggled, this, &PropertyPanel::onEndArrowToggled);
    // 默认隐藏线条特有控件（由 updateUI 控制显隐）
    m_lineStyleCombo->hide();
    m_startArrowCheck->hide();
    m_endArrowCheck->hide();
    // === 添加到 QFormLayout ===
    layout->addRow(m_fillLabel, m_fillButton);
    layout->addRow(m_strokeLabel, m_strokeButton);
    layout->addRow(m_widthLabel, m_widthSpinBox);
    layout->addRow(QStringLiteral("线型:"), m_lineStyleCombo);
    layout->addRow(QString(), m_startArrowCheck);   // 空字符串表示无标签
    layout->addRow(QString(), m_endArrowCheck);
    // 初始化默认外观
    m_fillButton->setStyleSheet(colorToStyleSheet(Qt::transparent));
    m_strokeButton->setStyleSheet(colorToStyleSheet(Qt::black));
    setLayout(layout);


        m_fontCombo = new QFontComboBox();
        m_fontSizeSpinBox = new QSpinBox();
        m_fontSizeSpinBox->setRange(6, 144);
        m_fontSizeSpinBox->setValue(14); // 默认 14 号字体

        // 默认隐藏文本控件（只有选中了文本才显示）
        m_fontCombo->hide();
        m_fontSizeSpinBox->hide();

        // 添加到现有的 QFormLayout 中
        layout->addRow(QStringLiteral("字体:"), m_fontCombo);
        layout->addRow(QStringLiteral("字号:"), m_fontSizeSpinBox);

        // 绑定信号槽（放在 new 之后才安全！）
        connect(m_fontCombo, &QFontComboBox::currentFontChanged, this, [this](const QFont &f){
            if (!m_scene) return;
            auto stack = qobject_cast<VectorDocument*>(m_scene->parent())->undoStack();
            for (auto item : m_scene->selectedItems()) {
                if (auto textItem = dynamic_cast<VectorTextItem*>(item)) {
                    stack->push(new SetPropertyCommand(textItem, "fontFamily", f.family()));
                }
            }
        });

        connect(m_fontSizeSpinBox, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int size){
            if (!m_scene) return;
            auto stack = qobject_cast<VectorDocument*>(m_scene->parent())->undoStack();
            for (auto item : m_scene->selectedItems()) {
                if (auto textItem = dynamic_cast<VectorTextItem*>(item)) {
                    stack->push(new SetPropertyCommand(textItem, "fontSize", size));
                }
            }
        });
}
void PropertyPanel::setScene(QGraphicsScene *scene)
{
    if (m_scene == scene) return;
    if (m_scene) {
        disconnect(m_scene, &QGraphicsScene::selectionChanged, this, &PropertyPanel::onSelectionChanged);
    }
    m_scene = scene;
    if (m_scene) {
        connect(m_scene, &QGraphicsScene::selectionChanged, this, &PropertyPanel::onSelectionChanged);
        onSelectionChanged(); // 初始化
    }
}
void PropertyPanel::onSelectionChanged()
{
    updatePanelFromSelection();
}
void PropertyPanel::updatePanelFromSelection()
{
//    if (!m_scene) {
//        setEnabled(false);
//        return;
//    }
//    QList<VectorItem*> selectedItems;
//    for (auto item : m_scene->selectedItems()) {
//        if (auto vecItem = dynamic_cast<VectorItem*>(item)) {
//            selectedItems << vecItem;
//        }
//    }
//    if (selectedItems.isEmpty()) {
//        setEnabled(false);
//        return;
//    }
//    setEnabled(true);
//    blockAllSignals(true);
//    // 获取第一个 item 的值作为初始显示（多选时若值不同，显示为灰色或特殊提示）
//    VectorItem *first = selectedItems.first();
//    // 填充色
//    m_fillButton->setStyleSheet(colorToStyleSheet(first->fillColor()));
//    // 描边色
//    m_strokeButton->setStyleSheet(colorToStyleSheet(first->strokeColor()));
//    // 线宽
//    m_widthSpinBox->setValue(first->strokeWidth());
//    blockAllSignals(false);

    if (!m_scene) {
            setVisible(false);
            return;
        }

        QList<QGraphicsItem*> selected = m_scene->selectedItems();
        if (selected.isEmpty()) {
            setVisible(false);
            return;
        }

        setVisible(true);

        // 检查类型
        bool hasLine = std::any_of(selected.begin(), selected.end(),
            [](QGraphicsItem *item) { return dynamic_cast<VectorLineItem*>(item) != nullptr; });
        bool hasRect = std::any_of(selected.begin(), selected.end(),
            [](QGraphicsItem *item) { return dynamic_cast<VectorRectItem*>(item) != nullptr; });


        // 检查是否有选中的文本
        bool hasText = std::any_of(selected.begin(), selected.end(),
                [](QGraphicsItem *item) { return dynamic_cast<VectorTextItem*>(item) != nullptr; });

            // 控制显隐
            m_fontCombo->setVisible(hasText);
            m_fontSizeSpinBox->setVisible(hasText);

        // 控制显隐
        m_fillLabel->setVisible(hasRect);
        m_fillButton->setVisible(hasRect);

        m_lineStyleCombo->setVisible(hasLine);
        m_startArrowCheck->setVisible(hasLine);
        m_endArrowCheck->setVisible(hasLine);

        // 获取第一个 VectorItem
        VectorItem *first = nullptr;
        for (auto item : selected) {
            if (auto vec = dynamic_cast<VectorItem*>(item)) {
                first = vec;
                break;
            }
        }

        if (!first) {
            setEnabled(false);
            return;
        }

        setEnabled(true);
        blockAllSignals(true);

        // 通用属性
        m_strokeButton->setStyleSheet(colorToStyleSheet(first->strokeColor()));
        m_widthSpinBox->setValue(first->strokeWidth());

        // 填充色（仅矩形有）
        if (hasRect) {
            m_fillButton->setStyleSheet(colorToStyleSheet(first->fillColor()));
        }

        // 线条特有属性
        if (hasLine && first) {
            if (auto line = dynamic_cast<VectorLineItem*>(first)) {
                // 设置线型
                int idx = m_lineStyleCombo->findData(static_cast<int>(line->penStyle()));
                if (idx >= 0) {
                    m_lineStyleCombo->setCurrentIndex(idx);
                }

                m_startArrowCheck->setChecked(line->hasStartArrow());
                m_endArrowCheck->setChecked(line->hasEndArrow());
            }
        }
        if (hasText && first) {
                if (auto textItem = dynamic_cast<VectorTextItem*>(first)) {
                    m_fontCombo->setCurrentFont(QFont(textItem->fontFamily()));
                    m_fontSizeSpinBox->setValue(textItem->fontSize());
                }
            }

        blockAllSignals(false);
}
void PropertyPanel::blockAllSignals(bool block)
{
    m_fillButton->blockSignals(block);
    m_strokeButton->blockSignals(block);
    m_widthSpinBox->blockSignals(block);
}
void PropertyPanel::onFillColorEdited(const QColor &color)
{
    if (!m_scene) return;
//    for (auto item : m_scene->selectedItems()) {
//        if (auto vecItem = dynamic_cast<VectorItem*>(item)) {
//            vecItem->setFillColor(color);
//        }
//    }
    auto stack = qobject_cast<VectorDocument*>(m_scene->parent())->undoStack();
        for (auto item : m_scene->selectedItems()) {
            if (auto vecItem = dynamic_cast<VectorItem*>(item)) {
                stack->push(new SetPropertyCommand(vecItem, "fillColor", color));
            }
        }
    m_fillButton->setStyleSheet(colorToStyleSheet(color));
}
void PropertyPanel::onStrokeColorEdited(const QColor &color)
{
    if (!m_scene) return;
//    for (auto item : m_scene->selectedItems()) {
//        if (auto vecItem = dynamic_cast<VectorItem*>(item)) {
//            vecItem->setStrokeColor(color);
//        }
//    }
    auto stack = qobject_cast<VectorDocument*>(m_scene->parent())->undoStack();
        for (auto item : m_scene->selectedItems()) {
            if (auto vecItem = dynamic_cast<VectorItem*>(item)) {
                stack->push(new SetPropertyCommand(vecItem, "strokeColor", color));
            }
        }
    m_strokeButton->setStyleSheet(colorToStyleSheet(color));
}
void PropertyPanel::onStrokeWidthEdited(double width)
{
    if (!m_scene) return;
//    for (auto item : m_scene->selectedItems()) {
//        if (auto vecItem = dynamic_cast<VectorItem*>(item)) {
//            vecItem->setStrokeWidth(width);
//        }
//    }
    auto stack = qobject_cast<VectorDocument*>(m_scene->parent())->undoStack();
        for (auto item : m_scene->selectedItems()) {
            if (auto vecItem = dynamic_cast<VectorItem*>(item)) {
                stack->push(new SetPropertyCommand(vecItem, "strokeWidth", width));
            }
        }
}
void PropertyPanel::onLineStyleChanged(int index)
{
    if (!m_scene) return;
    auto stack = qobject_cast<VectorDocument*>(m_scene->parent())->undoStack();
    int style = m_lineStyleCombo->itemData(index).toInt();
    for (auto item : m_scene->selectedItems()) {
        if (auto line = dynamic_cast<VectorLineItem*>(item)) {
            stack->push(new SetPropertyCommand(line, "penStyle", style));
        }
    }
}
void PropertyPanel::onStartArrowToggled(bool checked)
{
    applyLineArrowProperty("hasStartArrow", checked);
}
void PropertyPanel::onEndArrowToggled(bool checked)
{
    applyLineArrowProperty("hasEndArrow", checked);
}
void PropertyPanel::applyLineArrowProperty(const char *prop, bool value)
{
    if (!m_scene) return;
    auto stack = qobject_cast<VectorDocument*>(m_scene->parent())->undoStack();
    for (auto item : m_scene->selectedItems()) {
        if (auto line = dynamic_cast<VectorLineItem*>(item)) {
            stack->push(new SetPropertyCommand(line, prop, value));
        }
    }
}
