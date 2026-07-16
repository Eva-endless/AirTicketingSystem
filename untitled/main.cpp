#include "mainwindow.h"
#include <QApplication>
#include "ButtonSoundFilter.h"
#include "audiohelper.h"
#include "pagestatemanager.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    PageStateManager::getInstance();


    // 创建全局事件过滤器
    ButtonSoundFilter *soundFilter = new ButtonSoundFilter;
    // 给所有控件安装过滤器，自动监听按钮点击
    qApp->installEventFilter(soundFilter);

    MainWindow w;
    w.show();
    return a.exec();
}
