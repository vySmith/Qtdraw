#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include "vectordocument.h"
#include "toolmanager.h"
#include"propertypanel.h"
#include "vectorrectitem.h" // ← 添加这一行


QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class CanvasView;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    void createToolBars(); // 新增

    QGraphicsScene *m_scene;
    CanvasView *m_view;
    VectorDocument *m_document;   // ← 替代原来的 m_scene
    ToolManager *m_toolManager;

    PropertyPanel *m_propertyPanel = nullptr; // ← 正确命名！不是 propertyPanel

    bool maybeSave();
    void setCurrentFile(const QString &fileName);
    QString strippedName(const QString &fullFileName) const;
    QString m_currentFile;
    bool m_isModified = false;

private slots:
    void newFile();
    void openFile();
    bool saveFile();
    bool saveFileAs();
    void pasteFromClipboard();
    void deleteSelectedItems(); // 新增

};

#endif // MAINWINDOW_H
