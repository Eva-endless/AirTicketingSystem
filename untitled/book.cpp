#include "book.h"
#include "ui_book.h"
#include<QButtonGroup>
#include<QDate>
#include<QSqlError>
#include <QVariant>
#include <QVector>
#include <QtSql>
#include<QList>
#include"custommessagebox.h"
#include "pagestatemanager.h"
BookWidget::BookWidget(QWidget *parent,sqlconnection& dbo)
    : QWidget(parent)
    , ui(new Ui::BookWidget)
    ,tripGroup(new QButtonGroup(this))
    ,db(dbo)
{
    ui->setupUi(this);
    PageStateManager::getInstance()->registerPage(this);

    ui->Btn_oneway->setCheckable(true);
    ui->Btn_roundtrip->setCheckable(true);
    tripGroup->addButton(ui->Btn_oneway, 0);     // 单程
    tripGroup->addButton(ui->Btn_roundtrip, 1);  // 往返
    tripGroup->setExclusive(true);

    //数据库
    personaldb=db.getDB();
    // 连接按钮组信号
    connect(tripGroup, QOverload<QAbstractButton *>::of(&QButtonGroup::buttonClicked),
            this, [this](QAbstractButton *button) {
                if (button == ui->Btn_oneway) {
                    updateFormByTripType(0);  // 单程
                } else if (button == ui->Btn_roundtrip) {
                    updateFormByTripType(1);  // 往返
                }
            });
    updateFormByTripType(3);
    //去掉选择日期旁边的箭头
    ui->dateTimeEdit->setButtonSymbols(QAbstractSpinBox::NoButtons);
    ui->dateTimeEdit_2->setButtonSymbols(QAbstractSpinBox::NoButtons);
    //设置日期
    ui->dateTimeEdit->setDate(QDate::currentDate());


}

BookWidget::~BookWidget()
{
    delete ui;
}

void BookWidget::updateFormByTripType(int type)
{
    if(type==3){
        tripGroup->setExclusive(false);
        ui->lineEdit->setVisible(false);
        ui->lineEdit_2->setVisible(false);
        ui->lineEdit_3->setVisible(false);
        ui->lineEdit_4->setVisible(false);
        ui->lineEdit_5->setVisible(false);
        ui->label_2->setVisible(false);
        ui->Btn_search->setVisible(false);
        ui->Btn_oneway->setChecked(false);
        ui->Btn_roundtrip->setChecked(false);
        ui->dateTimeEdit->setVisible(false);
        ui->dateTimeEdit_2->setVisible(false);
        ui->label_3->setVisible(false);
        ui->label_4->setVisible(false);
    }

    if (type == 0) {  // 单程
        ui->Btn_oneway->setChecked(true);
        ui->Btn_roundtrip->setChecked(false);
        ui->lineEdit->setVisible(true);
        ui->lineEdit_2->setVisible(true);
        ui->lineEdit_3->setVisible(true);
        ui->lineEdit_4->setVisible(true);
        ui->label_2->setVisible(true);
        ui->lineEdit_5->setVisible(false);
        ui->Btn_search->setVisible(true);
        ui->dateTimeEdit->setVisible(true);
        ui->dateTimeEdit_2->setVisible(false);
        ui->label_3->setVisible(true);
        ui->label_4->setVisible(false);
    }
    else if (type == 1) {  // 往返
        ui->Btn_oneway->setChecked(false);
        ui->Btn_roundtrip->setChecked(true);
        ui->lineEdit->setVisible(true);
        ui->lineEdit_2->setVisible(true);
        ui->lineEdit_3->setVisible(true);
        ui->lineEdit_4->setVisible(true);
        ui->label_2->setVisible(true);
        ui->lineEdit_5->setVisible(true);
        ui->Btn_search->setVisible(true);
        ui->dateTimeEdit->setVisible(true);
        ui->dateTimeEdit_2->setVisible(true);
        ui->label_3->setVisible(true);
        ui->label_4->setVisible(true);
        ui->dateTimeEdit_2->setDate(ui->dateTimeEdit->date());
    }
    this->adjustSize();
}

void BookWidget::on_Btn_back_clicked()
{
    emit signalBackToHome();
    this->close();
    updateFormByTripType(3);
    qDebug()<<"back";
    qDebug()<<"*****";
}


QList<QVector<QVariant>> BookWidget::search(const QString flight_id,const QString city_from,const QString city_to,const QDate time_go){
    QList<QVector<QVariant>> results;
    //查询
    QSqlQuery q(personaldb);
    QString sql;
    if(flight_id.isEmpty()){
        sql="SELECT flight_no,city_from,city_to,time_begin,time_end,isTrans,price,city_trans,trans_begin,trans_end,airport_from,airport_to,airport_trans,plane_size "
                      " FROM flight_info WHERE city_from=? AND city_to=? AND time_begin>=? AND time_begin<? ";
    }else{
        sql="SELECT flight_no,city_from,city_to,time_begin,time_end,isTrans,price,city_trans,trans_begin,trans_end,airport_from,airport_to,airport_trans,plane_size "
                      " FROM flight_info WHERE flight_no=?  ";
    }

    //限制查询航班总数
    sql+=" ORDER BY time_begin LIMIT 200";
    //查询时间判断
    QDateTime start;
    QDateTime end=QDateTime(time_go.addDays(1),QTime(0,0,0));
    QDate today=QDate::currentDate();
    QTime nowTime=QTime::currentTime();
    if(time_go==today){
        //当天当前时间
        start=QDateTime(today,nowTime);
    }else{
        //目标出发日期0点
        start=QDateTime(time_go, QTime(0, 0, 0));
    }
    q.prepare(sql);
    if(flight_id.isEmpty()){
        q.addBindValue(city_from);
        q.addBindValue(city_to);
        q.addBindValue(start.toString("yyyy-MM-dd HH:mm:ss"));
        q.addBindValue(end.toString("yyyy-MM-dd HH:mm:ss"));
    }else{
        q.addBindValue(flight_id);
    }

    if(!q.exec()){
        qDebug() << "SQL ERROR:" << q.lastError().text();
        qDebug() << "Executed SQL:" << q.executedQuery();

        CustomMessageBox("查询错误",q.lastError().text()).exec();
        return results;
    }
    while(q.next()){
        QVector<QVariant> rec;
        for(int i=0;i<q.record().count();i++){
            rec.append(q.value(i));
        }
        results.append(rec);
    }
    return results;
}

void BookWidget::on_Btn_search_clicked()
{
    QString flight_id=ui->lineEdit->text().trimmed();
    QString city_from=ui->lineEdit_2->text().trimmed();
    QString city_to=ui->lineEdit_4->text().trimmed();
    QDate time_go=ui->dateTimeEdit->date();
    QDate time_back=ui->dateTimeEdit_2->date();
    bool isback=ui->lineEdit_5->isVisible();
    if(time_go<QDate::currentDate()){
        CustomMessageBox("警告","出发时间不能晚于当前时间！").exec();
        return;
    }
    if(isback&&(time_go>time_back)){
        CustomMessageBox("警告","返程时间不能早于出发时间！").exec();
        return;
    }
    if(flight_id.isEmpty()&&(city_from.isEmpty()||city_to.isEmpty())){
        CustomMessageBox("警告","航班号或者起始地点不能为空！").exec();
        return ;
    }
    //查询
    qDebug()<<time_go;
    QList<QVector<QVariant>> results_go=search(flight_id,city_from,city_to,time_go);
    QList<QVector<QVariant>> results_back;
    if(isback){
        if(!flight_id.isEmpty()){
            CustomMessageBox("警告","仅通过航班不可查询往返航班！").exec();
            return ;
        }
        results_back=search(flight_id,city_to,city_from,time_back);
    }
    if(results_go.isEmpty()||(isback&&results_back.isEmpty())){
        CustomMessageBox("警告","未查询到合适的航班！").exec();
        return ;
    }
    this->sw=new ShowWidget(nullptr,results_go,results_back,db);
    connect(sw,&ShowWidget::signalBackToBook,this,&BookWidget::show);
    this->hide();
    qDebug()<<"show";
    qDebug()<<"*****";

    sw->show();
}

