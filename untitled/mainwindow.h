#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPropertyAnimation>  // 属性动画头文件
#include <QLabel>              // 承载飞机的控件
#include <QParallelAnimationGroup>// 并行动画组（同时执行多个动画）
#include <QGraphicsOpacityEffect>  //透明度
#include <QShowEvent>
#include"login.h"
QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT
protected:
    // 正确重写showEvent：窗口显示时自动启动动画
    void showEvent(QShowEvent *event) override;
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:

    void on_Btn_start_clicked();

private:
    Ui::MainWindow *ui;
    LoginWidget *lw;
    QLabel *planeLabel;          // 飞机标签
    QParallelAnimationGroup *animGroup;      // 动画组
    QGraphicsOpacityEffect *opacityEffect;  // 新增：透明度效果对象
    sqlconnection* personaldb;
};
#endif // MAINWINDOW_H
