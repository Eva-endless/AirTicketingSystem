#ifndef AUDIOHELPER_H
#define AUDIOHELPER_H

#include <QObject>
#include <QMediaPlayer>
#include <QSoundEffect>
#include <QAudioOutput>

class AudioHelper :public QObject
{     Q_OBJECT
public:
    static AudioHelper* getInstance();

    void playBgm();          // 背景音乐播放
    void stopBgm();          // 背景音乐停止
    void pauseBgm();         // 背景音乐暂停
    // 点击音效接口
    void playClickSound();


private:
    AudioHelper(QObject *parent = nullptr);
    ~AudioHelper() = default;

    AudioHelper(const AudioHelper&) = delete;
    AudioHelper& operator=(const AudioHelper&) = delete;

    // 背景音乐相关
    QMediaPlayer *bgmPlayer;
    QAudioOutput *audioOutput;
    // 点击音效相关
    QSoundEffect *clickPlayer;
};

#endif // AUDIOHELPER_H
