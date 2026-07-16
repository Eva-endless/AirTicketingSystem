#include "staff.h"
#include"sqlconnection.h"
#include <QDebug>
#include <QApplication>
#include "ButtonSoundFilter.h"
#include "audiohelper.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    //数据库
    sqlconnection* personaldb=new sqlconnection();
    personaldb->DBOpen();

    // 创建全局事件过滤器
    ButtonSoundFilter *soundFilter = new ButtonSoundFilter;
    // 给所有控件安装过滤器，自动监听按钮点击
    qApp->installEventFilter(soundFilter);

    StaffWidget* sw=new StaffWidget(nullptr,*personaldb);
    sw->show();

    return a.exec();
}
