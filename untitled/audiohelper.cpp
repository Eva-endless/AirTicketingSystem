#include "audiohelper.h"
#include <QDebug>
#include <QTimer>
#include<QAudioOutput>
#include<QAudioDevice>
AudioHelper::AudioHelper(QObject *parent) : QObject(parent)
{
    audioOutput = new QAudioOutput(this);
    audioOutput-> setVolume(50);

    bgmPlayer = new QMediaPlayer(this);
    bgmPlayer->setAudioOutput(audioOutput);

    bgmPlayer->setSource(QUrl("qrc:/BackMusic.mp3"));

    connect(bgmPlayer, &QMediaPlayer::playbackStateChanged, this, [=](QMediaPlayer::PlaybackState state){
        if (state == QMediaPlayer::StoppedState && bgmPlayer->mediaStatus() == QMediaPlayer::EndOfMedia) {
            bgmPlayer->play();
        }
    });

    clickPlayer = new QSoundEffect(this);
    clickPlayer->setSource(QUrl("qrc:/click.wav"));
    clickPlayer->setVolume(0.8f);
    if (clickPlayer->status() == QSoundEffect::Error) {
        qDebug() << "音效加载失败：" << clickPlayer->source().toString();
    } else {
        qDebug() << "音效加载成功，状态：" << clickPlayer->status();
    }
}

AudioHelper* AudioHelper::getInstance()
{
    static AudioHelper instance;
    return &instance;
}


void AudioHelper::playClickSound()
{
    if (clickPlayer->status() == QSoundEffect::Ready) {
        clickPlayer->play();
    } else {
        qDebug() << "音效未准备好，状态：" << clickPlayer->status();
    }
}

void AudioHelper::playBgm()
{
    if (bgmPlayer->playbackState() != QMediaPlayer::PlayingState) {
        bgmPlayer->play();
    }
}

void AudioHelper::stopBgm()
{
    if (bgmPlayer->playbackState() != QMediaPlayer::StoppedState) {
        bgmPlayer->stop();
        bgmPlayer->setPosition(0);
    }
}
