#include "information.h"
#include "ui_information.h"
#include"login.h"
#include"register.h"
#include <QFileDialog>
#include <QPixmap>
#include <QDebug>
#include<QPainter>
#include<QPainterPath>
#include<QBuffer>
#include"custommessagebox.h"
#include "pagestatemanager.h"


InformationWidget::InformationWidget(QWidget *parent,sqlconnection& dbo)
    : QWidget(parent)
    , ui(new Ui::InformationWidget)
    ,db(dbo)
{
    ui->setupUi(this);
    PageStateManager::getInstance()->registerPage(this);
    personaldb=db.getDB();
    num=LoginWidget::getNum();
    num=num.trimmed();
    qDebug()<<num;
    ui->Btn_old_mima->setVisible(false);
    ui->Btn_new_mima->setVisible(false);
    ui->Btn_sure_mima->setVisible(false);
    ui->Btn_sure->setVisible(false);
    showname();
    showpicture();
}

InformationWidget::~InformationWidget()
{
    delete ui;
}

void InformationWidget::showname(){
    QString sql="SELECT name FROM passenger_info WHERE passenger_num=? ";
    QSqlQuery query(personaldb);
    query.prepare(sql);
    query.addBindValue(num);
    if(!query.exec()){
        qDebug()<<"SQL 执行失败！错误信息："<<query.lastError().text();
    }
    if(!query.next()){
        qDebug()<<"SQL 执行失败！错误信息："<<query.lastError().text();
    }
    QString username=query.value("name").toString();
    ui->show_name->setText(username);
}

void InformationWidget::showpicture(){
    QString sql="SELECT picture FROM passenger_info WHERE passenger_num=?";
    QSqlQuery query(personaldb);
    query.prepare(sql);
    query.addBindValue(num);
    if(!query.exec()){
        qDebug()<<"SQL 执行失败！错误信息："<<query.lastError().text();
        return ;
    }
    if(!query.next()){
        qDebug()<<"当前用户无头像信息"<<query.lastError().text();
        return;
    }
    QByteArray data=query.value("picture").toByteArray();
    if(data.isEmpty()){
        qDebug()<<"当前用户头像数据为空";
        return;
    }
    QPixmap pix;
    if(!pix.loadFromData(data)){
        qDebug() << "头像数据解析失败";
        return;
    }
    pix = makeround(pix);
    ui->picture->setPixmap(pix.scaled(ui->picture->size(),Qt::KeepAspectRatio,Qt::SmoothTransformation));
    qDebug() << "头像加载成功";
}

void InformationWidget::on_Btn_back_clicked()
{
    emit signalBackToHome();
    this->close();
    isLineEditVisible=false;
    ui->Btn_old_mima->setVisible(isLineEditVisible);
    ui->Btn_new_mima->setVisible(isLineEditVisible);
    ui->Btn_sure_mima->setVisible(isLineEditVisible);
    ui->Btn_sure->setVisible(isLineEditVisible);
    qDebug()<<"back";
    qDebug()<<"*****";
}


void InformationWidget::on_Btn_change_clicked()
{
    isLineEditVisible=!isLineEditVisible;
    ui->Btn_old_mima->setVisible(isLineEditVisible);
    ui->Btn_new_mima->setVisible(isLineEditVisible);
    ui->Btn_sure_mima->setVisible(isLineEditVisible);
    ui->Btn_sure->setVisible(isLineEditVisible);
}


QPixmap InformationWidget::makeround(const QPixmap &src)
{
    int size = qMin(src.width(), src.height());
    QPixmap target(size, size);
    target.fill(Qt::transparent);

    QPainter painter(&target);
    painter.setRenderHint(QPainter::Antialiasing, true);

    QPainterPath path;
    path.addEllipse(0, 0, size, size);
    painter.setClipPath(path);

    // 根据图片长宽比调整绘制位置，使其完全填充圆形
    painter.drawPixmap(0, 0, src);

    return target;
}


void InformationWidget::on_Btn_sure_2_clicked()
{
    //打开文件夹
    QString filePath=QFileDialog::getOpenFileName(
        this,
        "选择头像",
        "",
        "图片文件 (*.png *.jpg *.jpeg *.bmp)");
    //当用户点击取消
    if (filePath.isEmpty()) {
        return;
    }
    //QPixmap加载图片
    QPixmap pix(filePath);

    if(pix.isNull()){
        qDebug()<<"图片加载失败!";
        return;
    }
    //转为圆形
    pix=makeround(pix);
    //显示头像
    ui->picture->setPixmap(pix.scaled(
        ui->picture->size(),
        Qt::KeepAspectRatio,
        Qt::SmoothTransformation));
    //图片转为二进制
    QByteArray data;
    QBuffer buffer(&data);
    buffer.open(QIODevice::WriteOnly);
    pix.save(&buffer,"PNG",80);
    if(data.size()>16777216){
        CustomMessageBox("警告","图片大小超过16MB！请选择更小的图片").exec();
        return;
    }
    //存入数据库
    QString sql="UPDATE passenger_info SET picture=? WHERE passenger_num=? ";
    QSqlQuery query(personaldb);
    query.prepare(sql);
    query.addBindValue(data);
    query.addBindValue(num);
    if(query.exec()){
        CustomMessageBox("提示","头像修改成功").exec();
        return;
    }else{
        qDebug()<<"SQL 执行失败！错误信息："<<query.lastError().text();
        CustomMessageBox("警告","头像修改失败").exec();
        return;
    }

}


void InformationWidget::on_Btn_sure_clicked()
{
    QString past_pw=ui->Btn_old_mima->text().trimmed();
    QString pw=ui->Btn_new_mima->text().trimmed();
    QString check_pw=ui->Btn_sure_mima->text().trimmed();
    if(past_pw.isEmpty()){
        CustomMessageBox("警告","请输入旧密码！").exec();
        return ;
    }
    if(pw.isEmpty()||check_pw.isEmpty()){
        CustomMessageBox("警告","请输入新密码！").exec();
        return ;
    }
    if(pw!=check_pw){
        CustomMessageBox("警告","两次输入新密码不一致！").exec();
        return ;
    }
    QString sql="SELECT password FROM passenger_info WHERE passenger_num=? ";
    QSqlQuery query(personaldb);
    query.prepare(sql);
    query.addBindValue(num);
    if(!query.exec()){
        qDebug()<<"SQL 执行失败！错误信息："<<query.lastError().text();
        return;
    }
    if(!query.next()){
        qDebug()<<"SQL 执行失败！错误信息："<<query.lastError().text();
        return;
    }
    QString pre_pw=query.value("password").toString();
    if(pre_pw!=RegisterWidget::changepassword(past_pw)){
        CustomMessageBox("警告","旧密码输入错误！").exec();
        return ;
    }
    QString sql2 = "UPDATE passenger_info SET password =? WHERE passenger_num =? ";
    QSqlQuery query2(personaldb);
    if(!query2.prepare(sql2)){
        qDebug()<<"SQL 执行失败！错误信息："<<query2.lastError().text();
        return ;
    }
    query2.addBindValue(RegisterWidget::changepassword(pw));
    query2.addBindValue(num);
    if (query2.exec())
    {
        CustomMessageBox("提示","密码修改成功！").exec();
        ui->Btn_old_mima->clear();
        ui->Btn_new_mima->clear();
        ui->Btn_sure_mima->clear();
    }else{
        CustomMessageBox("警告","密码修改失败！").exec();
        qDebug()<<"SQL 执行失败！错误信息："<<query2.lastError().text();
    }

}







void InformationWidget::on_Btn_sure_3_clicked()
{
    LoginWidget *lw=new LoginWidget(nullptr,db);
    lw->show();
    this->close();
    qDebug()<<"login";
}

