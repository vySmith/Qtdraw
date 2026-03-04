#include "mainwindow.h"

#include <QApplication>
#include<QTextCodec>
int main(int argc, char *argv[])
{
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    // Qt 5 需要显式设置
    QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));
#endif
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();
}
