#ifndef BUTTONSOUNDFILTER_H
#define BUTTONSOUNDFILTER_H

#include <QObject>
#include <QEvent>
#include <QPushButton>
#include "audiohelper.h"

class ButtonSoundFilter : public QObject
{
    Q_OBJECT
protected:
    bool eventFilter(QObject *watched, QEvent *event) override
    {
        // 监听所有QPushButton的鼠标松开事件
        QPushButton *btn = qobject_cast<QPushButton*>(watched);
        if (btn && event->type() == QEvent::MouseButtonRelease) {
            // 播放MP3点击音效
            AudioHelper::getInstance()->playClickSound();
        }
        return QObject::eventFilter(watched, event);
    }
};

#endif // BUTTONSOUNDFILTER_H
