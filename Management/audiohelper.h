#ifndef AUDIOHELPER_H
#define AUDIOHELPER_H

#include <QObject>
#include <QSoundEffect>

class AudioHelper :public QObject
{     Q_OBJECT
public:
    static AudioHelper* getInstance();
    // 点击音效接口
    void playClickSound();


private:
    AudioHelper(QObject *parent = nullptr);
    ~AudioHelper() = default;

    AudioHelper(const AudioHelper&) = delete;
    AudioHelper& operator=(const AudioHelper&) = delete;

    // 点击音效相关
    QSoundEffect *clickPlayer;
};

#endif // AUDIOHELPER_H
