#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "canvasview.h"
#include <QGraphicsScene>
#include<QToolBar>
#include "propertypanel.h"
#include "vectoritem.h" // 确保能访问 VectorItem
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QColorDialog>
#include <QGraphicsItem>
#include <QStyle>
#include<QDockWidget>
#include<QFile>
#include<QFileDialog>
#include<QMessageBox>
#include<linetool.h>
#include <QClipboard>
#include <QMimeData>
#include <QApplication>
#include <QImage>
#include "vectorimageitem.h"
#include "undocommands.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // 创建场景（无限画布）
    //m_scene = new QGraphicsScene(this);
    //m_scene->setItemIndexMethod(QGraphicsScene::NoIndex); // 提升大量 item 性能

    // 创建自定义视图
    //m_view = new CanvasView(m_scene, this);


    m_document = new VectorDocument(this);
    //m_view = new CanvasView(m_document->scene(), this); // ← 传入 document 的 scene
    //m_view->setFrameShape(QFrame::NoFrame);
    m_toolManager = new ToolManager(m_document, this);
    m_view = new CanvasView(m_document->scene(), this);
    m_view->setToolManager(m_toolManager); // ← 关键连接！
    // 设置为主窗口中心部件
    setCentralWidget(m_view);

    // 可选：设置初始背景色
    m_view->setBackgroundBrush(Qt::white);
    createToolBars();

    // 创建属性面板
    m_propertyPanel = new PropertyPanel(this);
    m_propertyPanel->setScene(m_document->scene()); // 关键：绑定 scene

    // 将属性面板放入主窗口右侧
    // 创建 DockWidget
    QDockWidget *dock = new QDockWidget("属性", this);
    dock->setWidget(m_propertyPanel); // 设置内容
    addDockWidget(Qt::RightDockWidgetArea, dock); // 添加到主窗口


    // 创建编辑菜单
    auto editMenu = menuBar()->addMenu(QStringLiteral("编辑"));

    QAction *undoAction = m_document->undoStack()->createUndoAction(this, QStringLiteral("撤销"));
    QAction *redoAction = m_document->undoStack()->createRedoAction(this, QStringLiteral("重做"));
    undoAction->setShortcuts(QKeySequence::Undo); // Ctrl+Z
    redoAction->setShortcuts(QKeySequence::Redo); // Ctrl+Y

    editMenu->addAction(undoAction);
    editMenu->addAction(redoAction);

    auto fileMenu = menuBar()->addMenu(QStringLiteral("文件(&F)"));
    fileMenu->addAction(QStringLiteral("新建(&N)"), this, &MainWindow::newFile, QKeySequence::New);
    fileMenu->addAction(QStringLiteral("打开(&O)..."), this, &MainWindow::openFile, QKeySequence::Open);
    fileMenu->addAction(QStringLiteral("保存(&S)"), this, &MainWindow::saveFile, QKeySequence::Save);
    fileMenu->addAction(QStringLiteral("另存为..."), this, &MainWindow::saveFileAs);

    // 在创建 Edit 菜单的地方加入粘贴动作
    QAction *pasteAction = new QAction(QStringLiteral("粘贴(&P)"), this);
    pasteAction->setShortcuts(QKeySequence::Paste); // 自动绑定 Ctrl+V
    connect(pasteAction, &QAction::triggered, this, &MainWindow::pasteFromClipboard);
    editMenu->addAction(pasteAction);

    // 在 MainWindow 构造函数中，添加到 Edit 菜单：
    QAction *deleteAction = new QAction(QStringLiteral("删除(&D)"), this);
    // 绑定键盘的 Delete 键和 Mac 的 Backspace 键
    deleteAction->setShortcuts({QKeySequence::Delete, QKeySequence(Qt::Key_Backspace)});
    connect(deleteAction, &QAction::triggered, this, &MainWindow::deleteSelectedItems);
    editMenu->addAction(deleteAction);



    // 初始化为空文件
    setCurrentFile(QString());
}

MainWindow::~MainWindow()
{
    delete ui;
}


// 实现槽函数
void MainWindow::deleteSelectedItems()
{
    QList<QGraphicsItem*> selected = m_document->scene()->selectedItems();
    if (selected.isEmpty()) return;

    // 压入删除命令
    auto cmd = new RemoveItemCommand(m_document, selected);
    m_document->undoStack()->push(cmd);
}

void MainWindow::pasteFromClipboard()
{
    const QClipboard *clipboard = QApplication::clipboard();
    const QMimeData *mimeData = clipboard->mimeData();

    QPixmap pixmap;

    // 情况1：直接复制的图片像素（例如截图工具、网页右键复制图片）
    if (mimeData->hasImage()) {
        QImage image = qvariant_cast<QImage>(mimeData->imageData());
        pixmap = QPixmap::fromImage(image);
    }
    // 情况2：复制的本地图片文件（例如在资源管理器中 Ctrl+C 复制文件）
    else if (mimeData->hasUrls()) {
        QList<QUrl> urlList = mimeData->urls();
        for (const QUrl &url : urlList) {
            if (url.isLocalFile()) {
                QPixmap temp(url.toLocalFile());
                if (!temp.isNull()) {
                    pixmap = temp;
                    break; // 只粘贴第一张
                }
            }
        }
    }

    if (pixmap.isNull()) {
        // 剪贴板里没有图片数据
        return;
    }

    // 创建图片图元
    auto *imageItem = new VectorImageItem(pixmap);

    // 把图片放在视图的中心位置
    QPointF viewCenter = m_view->mapToScene(m_view->viewport()->rect().center());
    // 居中偏移
    imageItem->setPos(viewCenter.x() - pixmap.width() / 2.0,
                      viewCenter.y() - pixmap.height() / 2.0);

    // 👇 必须加这一行！先把图元放入场景，再创建命令！
    m_document->scene()->addItem(imageItem);
    // 压入撤销栈
    auto cmd = new AddItemCommand(m_document, imageItem);
    m_document->undoStack()->push(cmd);
}

void MainWindow::createToolBars()
{
    QToolBar *toolBar = addToolBar("Tools");

    // 创建 QActionGroup 实现互斥选择
    QActionGroup *toolGroup = new QActionGroup(this);
    toolGroup->setExclusive(true); // 关键！只允许一个被选中

    QAction *selectAction = new QAction("Select", this);
    selectAction->setCheckable(true);
    selectAction->setChecked(true); // 默认选中
    connect(selectAction, &QAction::triggered, this, [this]() {
        m_toolManager->setCurrentTool(ToolManager::Select);
    });

    QAction *rectAction = new QAction("Rectangle", this);
    rectAction->setCheckable(true);
    connect(rectAction, &QAction::triggered, this, [this]() {
        m_toolManager->setCurrentTool(ToolManager::Rectangle);
    });

    // 在工具栏添加按钮
    QAction *lineAction = new QAction("line", this);
    lineAction->setCheckable(true);
    connect(lineAction, &QAction::triggered, this, [this]() {
        m_toolManager->setCurrentTool(ToolManager::Line);
    });

    QAction *freehandAction = new QAction("Pencil", this);
       freehandAction->setCheckable(true);
       connect(freehandAction, &QAction::triggered, this, [this]() {
           m_toolManager->setCurrentTool(ToolManager::Freehand);
       });

       QAction *textAction = new QAction("Text", this);
           textAction->setCheckable(true);
           connect(textAction, &QAction::triggered, this, [this]() {
               m_toolManager->setCurrentTool(ToolManager::Text);
           });



    // 将两个 action 加入同一个 group
    toolGroup->addAction(selectAction);
    toolGroup->addAction(rectAction);
    toolGroup->addAction(lineAction);
    toolGroup->addAction(freehandAction); // 互斥组
    toolGroup->addAction(textAction);
    // 添加到工具栏
    toolBar->addAction(selectAction);
    toolBar->addAction(rectAction);
    toolBar->addAction(lineAction);
    toolBar->addAction(freehandAction);   // 工具栏
    toolBar->addAction(textAction);




}

void MainWindow::newFile()
{
    // 检查是否需要保存现有工作
    if (maybeSave()) {
        // 执行新建文件的操作，比如清空画布、重置文档状态等
        m_document->clear();
        setCurrentFile(QString());
    }
}



void MainWindow::openFile()
{
    if (maybeSave()) {
        QString fileName = QFileDialog::getOpenFileName(
            this, QStringLiteral("打开文件"), QDir::homePath(), QStringLiteral("矢量文件 (*.json)"));
        if (!fileName.isEmpty()) {
            QFile file(fileName);
            if (!file.open(QIODevice::ReadOnly)) {
                QMessageBox::warning(this, QStringLiteral("打开失败"), file.errorString());
                return;
            }
            QJsonParseError error;
            QJsonDocument doc = QJsonDocument::fromJson(file.readAll(), &error);
            if (error.error != QJsonParseError::NoError) {
                QMessageBox::warning(this, QStringLiteral("格式错误"), error.errorString());
                return;
            }
            if (m_document->fromJson(doc)) {
                setCurrentFile(fileName);
            } else {
                QMessageBox::warning(this, QStringLiteral("加载失败"), QStringLiteral("无法解析文件内容。"));
            }
        }
    }
}

bool MainWindow::saveFile()
{
    if (m_currentFile.isEmpty()) {
        return saveFileAs();
    } else {
        QFile file(m_currentFile);
        if (!file.open(QIODevice::WriteOnly)) {
            QMessageBox::warning(this, QStringLiteral("保存失败"), file.errorString());
            return false;
        }
        file.write(m_document->toJson().toJson());
        setCurrentFile(m_currentFile);
        return true;
    }
}

bool MainWindow::saveFileAs()
{
    QString fileName = QFileDialog::getSaveFileName(
        this, QStringLiteral("另存为"), QDir::homePath(),
        QStringLiteral("矢量文件 (*.json)"));
    if (fileName.isEmpty()) return false;

    if (!fileName.endsWith(".json", Qt::CaseInsensitive)) {
        fileName += ".json";
    }

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly)) {
        QMessageBox::warning(this, QStringLiteral("保存失败"), file.errorString());
        return false;
    }
    file.write(m_document->toJson().toJson());
    setCurrentFile(fileName);
    return true;
}

// ===== 辅助函数 =====

bool MainWindow::maybeSave()
{
    if (m_isModified) {
        QMessageBox::StandardButton ret;
        ret = QMessageBox::warning(this, QStringLiteral("未保存的更改"),
                                   QStringLiteral("当前文档已修改。\n是否保存更改？"),
                                   QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
        if (ret == QMessageBox::Save) {
            return saveFile();
        } else if (ret == QMessageBox::Cancel) {
            return false;
        }
    }
    return true;
}

void MainWindow::setCurrentFile(const QString &fileName)
{
    m_currentFile = fileName;
    m_isModified = false;
    m_document->undoStack()->setClean(); // 标记撤销栈为干净状态

    QString shownName = fileName.isEmpty() ? QStringLiteral("未命名") : strippedName(fileName);
    setWindowTitle(QStringLiteral("%1[*] - 矢量绘图工具").arg(shownName));
}

QString MainWindow::strippedName(const QString &fullFileName) const
{
    return QFileInfo(fullFileName).fileName();
}
