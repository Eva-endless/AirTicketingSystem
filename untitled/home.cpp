#include "home.h"
#include "ui_home.h"
#include"book.h"
#include"information.h"
#include"management.h"
#include"show.h"
#include <QSqlDatabase>
#include <QDateTime>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

HomeWidget::HomeWidget(QWidget *parent, sqlconnection& dbo)
    : QWidget(parent)
    , ui(new Ui::HomeWidget)
    ,db(dbo)
{
    ui->setupUi(this);
    personaldb = db.getDB();

    QList<QVector<QVariant>> emptyFlights;
    this->sw=new ShowWidget(nullptr, emptyFlights, emptyFlights, db);
    qDebug() << "HomeWidget：创建sw实例" << (sw != nullptr ? "成功" : "失败");
    sw->hide();
    this->mw=new ManagementWidget(parent, dbo, sw);
    qDebug() << "HomeWidget：创建mw并传入sw" << (mw != nullptr ? "成功" : "失败");

    connect(sw, &ShowWidget::signalBackToManagement, this, [=]() {
        this->hide();
        mw->show();
        sw->hide();
        qDebug() << "hw：sw->mw";
    });

    connect(sw, &ShowWidget::signalBackToBook, this, [=]() {
        this->hide();
        bw->show(); // 普通购票返回 BookWidget
        sw->hide();
        qDebug() << "hw：sw->bw";
    });

    this->bw=new BookWidget(parent, dbo);



}

HomeWidget::~HomeWidget()
{
    delete ui;
    delete bw;
    delete iw;
    delete mw;
    delete rw;
    delete seatw;
    delete sw;
}

void HomeWidget::isFinished(){
    if (!personaldb.isOpen()) {
        qDebug() << "时间判定，数据库未连接，判定失败";
        return;
    }

    QDateTime currentTime = QDateTime::currentDateTime();
    QString currentTimeStr = currentTime.toString("yyyy-MM-dd HH:mm:ss");
    qDebug() << "时间判定，当前系统时间：" << currentTimeStr;

    //favourite_order
    QSqlQuery queryFav(personaldb);
    QString sqlFav = QString(R"(
        update favourite_order fo
        join flight_info fi on fo.flight_num = fi.flight_no
        set fo.isfinished = case
            when fi.time_begin > '%1' THEN 0
            else 1
        end
    )").arg(currentTimeStr);

    if (queryFav.exec(sqlFav)) {
        qDebug() << "时间判定，favourite_order更新成功，影响行数：" << queryFav.numRowsAffected();
    } else {
        qDebug() << "时间判定，favourite_order更新失败：" << queryFav.lastError().text();
    }

    //order_info
    QSqlQuery queryOrder(personaldb);
    QString sqlOrder = QString(R"(
        update order_info oi
        join flight_info fi on oi.flight_num = fi.flight_no
        set oi.isfinished = case
            when fi.time_begin > '%1' then 0
            else 1
        end
    )").arg(currentTimeStr);

    if (queryOrder.exec(sqlOrder)) {
        qDebug() << "时间判定，order_info更新成功，影响行数：" << queryOrder.numRowsAffected();
    } else {
        qDebug() << "时间判定，order_info更新失败：" << queryOrder.lastError().text();
    }
}

void HomeWidget::on_Btn_book_clicked()
{
    connect(bw,&BookWidget::signalBackToHome,this,&HomeWidget::show);
    this->hide();
    qDebug()<<"book";
    qDebug()<<"*****";
    bw->show();
    isFinished();
}


void HomeWidget::on_Btn_info_clicked()
{
    this->iw=new InformationWidget(nullptr,db);
    connect(iw,&InformationWidget::signalBackToHome,this,&HomeWidget::show);
    this->hide();
    qDebug()<<"information";
    qDebug()<<"*****";
    iw->show();
    isFinished();
}


void HomeWidget::on_Btn_order_clicked()
{
    connect(mw,&ManagementWidget::signalBackToHome,this,&HomeWidget::show);
    this->hide();
    qDebug()<<"management";
    qDebug()<<"*****";
    mw->show();
    mw->setpage();
    isFinished();
}


void HomeWidget::on_Btn_reim_clicked()
{
    this->hide();
    qDebug()<<"reimbursement";
    qDebug()<<"*****";
    this->rw=new ReimbursementWidget(nullptr,db);
    connect(rw,&ReimbursementWidget::signalBackToHome,this,&HomeWidget::show);
    rw->show();
    rw->load_userorder();
    isFinished();
}


void HomeWidget::on_Btn_seat_clicked()
{
    this->seatw=new SeatWidget(nullptr,db);
    connect(seatw,&SeatWidget::signalBackToHome,this,&HomeWidget::show);
    this->hide();
    qDebug()<<"seat";
    qDebug()<<"*****";
    seatw->show();
    seatw->load_userorder();
    isFinished();
}

