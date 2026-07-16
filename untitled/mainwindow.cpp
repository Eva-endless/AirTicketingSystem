#include "mainwindow.h"
#include "ui_mainwindow.h"
#include"sqlconnection.h"
#include "pagestatemanager.h"
#include <QEasingCurve>
#include <QDebug>
#include "login.h"
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    ,personaldb(new sqlconnection())
{
    ui->setupUi(this);
    PageStateManager::getInstance()->registerPage(this);
    personaldb->DBOpen();
    this->lw=new LoginWidget(parent,*personaldb);

    ui->Btn_start->hide();
    QGraphicsOpacityEffect *btnOpacity = new QGraphicsOpacityEffect(ui->Btn_start);
    btnOpacity->setOpacity(0.0);
    ui->Btn_start->setGraphicsEffect(btnOpacity);

    //飞机动画
    planeLabel = new QLabel(this);
    QPixmap planePix(":/:/plane.png");
    if (planePix.isNull()) {
        qDebug() << "[错误] 飞机图片加载失败！请检查qrc资源";
        planeLabel->setFixedSize(221, 121);
    } else {
        qDebug() << "[成功] 飞机图片加载成功";
        planeLabel->setPixmap(planePix.scaled(221, 121, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        planeLabel->setFixedSize(221, 121);
    }

    //透明化
    planeLabel->setStyleSheet("background: transparent;");
    planeLabel->setAttribute(Qt::WA_TranslucentBackground, true);
    planeLabel->setAutoFillBackground(false);
    planeLabel->raise();

    opacityEffect = new QGraphicsOpacityEffect(planeLabel);
    opacityEffect->setOpacity(0.0); // 初始透明
    planeLabel->setGraphicsEffect(opacityEffect);
    planeLabel->move(-100, 381); // 初始位置

    QPropertyAnimation *posAnim = new QPropertyAnimation(planeLabel, "pos", this);
    posAnim->setStartValue(QPoint(-100, 381));  // 起始点
    posAnim->setEndValue(QPoint(529, 381));   // 结束点
    posAnim->setDuration(3000);
    posAnim->setEasingCurve(QEasingCurve::OutQuad);


    QPropertyAnimation *opacityAnim = new QPropertyAnimation(opacityEffect, "opacity", this);
    opacityAnim->setStartValue(0.0);
    opacityAnim->setEndValue(1.0);
    opacityAnim->setDuration(1000);
    opacityAnim->setEasingCurve(QEasingCurve::InQuad);

    // 动画组
    animGroup = new QParallelAnimationGroup(this);
    animGroup->addAnimation(posAnim);
    animGroup->addAnimation(opacityAnim);

    connect(animGroup, &QParallelAnimationGroup::finished, this, [=](){
        QPropertyAnimation *btnAnim = new QPropertyAnimation(btnOpacity, "opacity", this);
        btnAnim->setStartValue(0.0);
        btnAnim->setEndValue(1.0);
        btnAnim->setDuration(500);
        ui->Btn_start->raise();
        ui->Btn_start->show();
        btnAnim->start(QAbstractAnimation::DeleteWhenStopped); // 动画结束后自动释放
    });
}

MainWindow::~MainWindow()
{
    delete ui;
    delete animGroup;
    delete opacityEffect;
    delete lw;
}

void MainWindow::on_Btn_start_clicked()
{
    this->hide();
    qDebug() <<"Start......";
    qDebug() <<"*****";
    lw->show();
}

void MainWindow::showEvent(QShowEvent *event)
{
    QMainWindow::showEvent(event);
    animGroup->start();
}


