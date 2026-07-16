#include "pagestatemanager.h"
#include <QEvent>
#include <QApplication>
#include <QDebug>
#include "audiohelper.h"
#include "pagestatemanager.h"

PageStateManager* PageStateManager::getInstance()
{
    static PageStateManager instance;
    return &instance;
}

PageStateManager::PageStateManager(QObject *parent) : QObject(parent)
{
    musicWhitelist.insert("LoginWidget");
    musicWhitelist.insert("RegisterWidget");
    musicWhitelist.insert("MainWindow");
}

// 注册页面：给页面安装事件过滤器，监听显示/隐藏
void PageStateManager::registerPage(QWidget *page)
{
    if (page) {
        page->installEventFilter(this);
    }
}

// 核心：检查当前显示的页面是否在白名单中
void PageStateManager::checkCurrentPageState()
{
    // 修复：遍历所有可见窗口，找到当前激活的页面
    QWidget *currentPage = nullptr;
    foreach (QWidget *w, QApplication::topLevelWidgets()) {
        if (w->isVisible() && w->isActiveWindow()) {
            currentPage = w;
            break;
        }
    }
    if (!currentPage) return;

    QString pageClassName = currentPage->metaObject()->className();
    qDebug() << "当前显示页面：" << pageClassName;

    if (musicWhitelist.contains(pageClassName)) {
        AudioHelper::getInstance()->playBgm();
    } else {
        AudioHelper::getInstance()->stopBgm();
    }
}

// 事件过滤：监听页面的显示/隐藏/激活事件
bool PageStateManager::eventFilter(QObject *watched, QEvent *event)
{
    QWidget *page = qobject_cast<QWidget*>(watched);
    if (!page) return QObject::eventFilter(watched, event);

    // 监听页面显示/隐藏/激活事件（覆盖所有切换场景）
    if (event->type() == QEvent::Show ||
        event->type() == QEvent::Hide ||
        event->type() == QEvent::WindowActivate) {
        checkCurrentPageState(); // 每次切换都检查状态
    }

    return QObject::eventFilter(watched, event);
}
