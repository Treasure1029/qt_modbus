#include "mainwindow.h"

#include <QApplication>
#include <QTextCodec>
#include <stdlib.h>

int main(int argc, char *argv[])
{

    // ===== 加入这两行强制 Qt 使用 UTF-8 处理本地字符串 =====
        QTextCodec *codec = QTextCodec::codecForName("UTF-8");
        QTextCodec::setCodecForLocale(codec);
        // ==================================================
    qputenv("QT_IM_MODULE", QByteArray("qtvirtualkeyboard"));

    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();
}
