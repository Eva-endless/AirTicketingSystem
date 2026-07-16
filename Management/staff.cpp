#include "staff.h"
#include "ui_staff.h"
#include <QProcess>
#include"custommessagebox.h"

StaffWidget::StaffWidget(QWidget *parent,sqlconnection& dbo)
    : QWidget(parent)
    , ui(new Ui::StaffWidget)
    ,db(dbo)
{
    ui->setupUi(this);

    //设置不被用户端遮住
    this->activateWindow();
    this->raise();
    this->setWindowState( (windowState() & ~Qt::WindowMinimized) | Qt::WindowActive );

    this->stfinw=new StfinfoWidget(nullptr,db);
    this->stfblow=new StfblockWidget(nullptr,db);
    this->stfmodiw=new StfmodiWidget(nullptr,db);
}

StaffWidget::~StaffWidget()
{
    delete ui;
}

void StaffWidget::on_Btn_userinfo_clicked()
{
    connect(stfinw,&StfinfoWidget::signalsBackToStaff,this,&StaffWidget::show);
    this->hide();
    qDebug()<<"stf_info";
    qDebug()<<"*****";
    stfinw->show();
}


void StaffWidget::on_Btn_blocked_clicked()
{
    connect(stfblow,&StfblockWidget::signalsBackToStaff,this,&StaffWidget::show);
    this->hide();
    qDebug()<<"stf_block";
    qDebug()<<"*****";
    stfblow->show();
}


void StaffWidget::on_Btn_modi_clicked()
{
    connect(stfmodiw,&StfmodiWidget::signalsBackToStaff,this,&StaffWidget::show);
    this->hide();
    qDebug()<<"stf_modify";
    qDebug()<<"*****";
    stfmodiw->show();
}


void StaffWidget::on_pushButton_clicked()
{
    QString exePath = "D:/learnqt/untitled/build/Desktop_Qt_6_9_3_MinGW_64_bit-Release/release/untitled.exe";

    QProcess::startDetached(exePath);
    this->close();
}

