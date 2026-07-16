#ifndef PAGESTATEMANAGER_H
#define PAGESTATEMANAGER_H

#include <QObject>
#include <QWidget>
#include <QSet>
#include <QEvent>
#include <QTimer>

class PageStateManager : public QObject
{
    Q_OBJECT
public:
    static PageStateManager* getInstance();

    void registerPage(QWidget *page);

private:
    PageStateManager(QObject *parent = nullptr);
    ~PageStateManager() = default;
    PageStateManager(const PageStateManager&) = delete;
    PageStateManager& operator=(const PageStateManager&) = delete;

    // 音乐白名单：仅这三个页面显示时播放音乐
    QSet<QString> musicWhitelist;

    // 检查当前显示的页面是否在白名单中
    void checkCurrentPageState();

protected:
    // 事件过滤：监听所有页面的显示/隐藏事件
    bool eventFilter(QObject *watched, QEvent *event) override;
};

#endif // PAGESTATEMANAGER_H
