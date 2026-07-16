#include "stfinfo2.h"
#include "ui_stfinfo2.h"
#include <QDebug>
#include <QSqlQuery>
#include <QToolTip>
#include"custommessagebox.h"

Stfinfo2Widget::Stfinfo2Widget(QWidget *parent, sqlconnection& dbo)
    : QWidget(parent)
    , ui(new Ui::Stfinfo2Widget)
    ,db(dbo)
{
    ui->setupUi(this);
    personaldb = db.getDB();
}

Stfinfo2Widget::~Stfinfo2Widget()
{
    delete ui;
}

void Stfinfo2Widget::on_Btn_back_clicked()
{
    emit signalsBackToStfinfoWithIndex(0);
    this->close();
    qDebug()<<"back";
    qDebug()<<"*****";
}

void Stfinfo2Widget::setSelectedOrder(const QString& order_data, const QString& flight_data){
    order_num = order_data;
    flight_num = flight_data;
    qDebug() << "接收的订单号：" << order_num << "，航班号：" << flight_num;


    QString Sql1 = "select company, airport_from, airport_to, isTrans, time_begin, time_end, airport_trans, trans_begin, trans_end from flight_info where flight_no=?";
    QSqlQuery query1(personaldb);
    query1.prepare(Sql1);
    query1.addBindValue(flight_num);

    if(!query1.exec() || !query1.next()){
        qDebug() << "未能查询航班相关信息";
        CustomMessageBox("提示", "未能查询航班信息").exec();
        return;
    }

    company = query1.value(0).toString();
    airport_from = query1.value(1).toString();
    airport_to = query1.value(2).toString();
    isTrans = query1.value(3).toString().trimmed();
    time_begin = query1.value(4).toDateTime();
    time_end = query1.value(5).toDateTime();
    airport_trans = query1.value(6).toString();
    trans_begin = query1.value(7).toDateTime();
    trans_end = query1.value(8).toDateTime();

    if(seat_no == ""){
        seat_no = "未知";
    }

    QString Sql2 = "select fpassenger_name, fpassenger_id, seat_type, price, seat_no, ispaid, isfinished from order_info where order_num=?";
    QSqlQuery query2(personaldb);
    query2.prepare(Sql2);
    query2.addBindValue(order_num);

    if (!query2.exec() || !query2.next()){
        qDebug() << "未能查询订单相关信息";
        CustomMessageBox("提示", "未能查询订单").exec();
        seat_type = "未知";
        return;
    }

    fpassenger_name = query2.value(0).toString();
    fpassenger_id = query2.value(1).toString();
    seat_type = query2.value(2).toString();
    price = query2.value(3).toString();
    seat_no = query2.value(4).toString();
    ispaid = query2.value(5).toBool();
    isfinished = query2.value(6).toBool();

    ui->order_num_lb->setText("订单编号："+order_num);
    ui->flight_num_lb->setText("航班号："+flight_num);
    ui->company_lb->setText("航空公司："+company);
    ui->istrans_lb->setText("是否中转："+isTrans);
    ui->time_begin_lb->setText("起飞时间：" + time_begin.toString("yyyy-MM-dd HH:mm"));
    ui->time_end_lb->setText("到达时间：" + time_end.toString("yyyy-MM-dd HH:mm"));
    ui->seat_type_lb->setText("座位类型：" + seat_type);
    ui->isfinish_lb->setText("航班状态：" + (isfinished?QString("已完成"):QString("未完成")));
    ui->ispaid_lb->setText("支付状态：" + (ispaid?QString("已支付") : QString("未支付")));
    ui->iscancel_lb->setText("订单是否取消：未取消");
    ui->fpassenger_name_lb->setText("乘机人："+fpassenger_name);
    ui->fpassenger_id_lb->setText("身份证号码："+fpassenger_id);
    ui->city_from_lb->setText("出发机场："+airport_from);
    ui->city_to_lb->setText("目的机场："+airport_to);
    ui->price_lb->setText("订单价格：￥"+price);
    ui->seat_lb->setText("座位："+seat_no);

    bool hasTrans = (isTrans == "是");
    ui->istrans_lb->setProperty("hasTrans", hasTrans);

    qDebug() << "中转信息 - hasTrans:" << hasTrans;
    qDebug() << "city_trans:" << airport_trans;
    qDebug() << "trans_begin:" << trans_begin.toString("yyyy-MM-dd HH:mm");
    qDebug() << "trans_end:" << trans_end.toString("yyyy-MM-dd HH:mm");
}


bool Stfinfo2Widget::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == ui->istrans_lb) {
        if (event->type() == QEvent::Enter) {
            if (ui->istrans_lb->property("hasTrans").toBool()) {
                QString transCity = airport_trans.isEmpty() ? "无" : airport_trans;
                QString transBegin = trans_begin.isValid() ? trans_begin.toString("yyyy-MM-dd HH:mm") : "无";
                QString transEnd = trans_end.isValid() ? trans_end.toString("yyyy-MM-dd HH:mm") : "无";

                QString tip = QString("中转信息：\n中转机场：%1\n中转开始时间：%2\n中转结束时间：%3").arg(transCity).arg(transBegin).arg(transEnd);
                QPoint globalPos = ui->istrans_lb->mapToGlobal(QPoint(0, ui->istrans_lb->height()));
                QToolTip::showText(globalPos, tip, ui->istrans_lb, QRect(), 30000);
            }
        }
        else if (event->type() == QEvent::Leave) {
            QToolTip::hideText();
        }
    }
    return QWidget::eventFilter(watched, event);

}

void Stfinfo2Widget::on_Btn_start_clicked()
{
    if(ui->isfinish_lb->text()=="航班状态：已完成"){
        CustomMessageBox("提示", "订单已完成，不可改签").exec();
        return;
    }
    emit signalsBackToStfinfoWithIndex(2);
    this->close();
}


void Stfinfo2Widget::on_Btn_start_2_clicked()
{
    if(ui->isfinish_lb->text()=="航班状态：已完成"){
        CustomMessageBox("提示", "订单已完成，不可退票").exec();
        return;
    }
    QString sql = "select cancel_price from order_info where order_num=?";
    QSqlQuery query(personaldb);
    query.prepare(sql);
    query.addBindValue(order_num);

    if(!query.exec()){
        CustomMessageBox("错误","订单信息获取失败！").exec();
        qDebug() << "获取订单取消价格失败";
        return;
    }
    if(!query.next()){
        CustomMessageBox("错误", "该订单无取消费用信息！").exec();
        return;
    }

    cancel_price = query.value(0).toDouble();


    //点击“取消”直接返回
    if (CustomMessageBox("确认取消",QString("确定要取消订单%1吗？取消费用为：%2").arg(order_num).arg(cancel_price),true).exec() != QDialog::Accepted) {
        return;
    }

    personaldb.transaction();

    QString querySql = "SELECT flight_num, seat_type FROM order_info WHERE order_num=?";
    QSqlQuery query2(personaldb);
    query2.prepare(querySql);
    query2.addBindValue(order_num);

    if (query2.exec() && query2.next()) {
        QString flightNo = query2.value(0).toString();
        QString seatType = query2.value(1).toString();

        //恢复航班票数（票数+1）
        QSqlQuery updateTicketQuery(personaldb);
        QString ticketSql;
        if (seatType == "经济舱") {
            ticketSql = "UPDATE flight_info SET ticket = ticket + 1 WHERE flight_no = ?";
        } else {
            ticketSql = "UPDATE flight_info SET vip_ticket = vip_ticket + 1 WHERE flight_no = ?";
        }

        updateTicketQuery.prepare(ticketSql);
        updateTicketQuery.addBindValue(flightNo);
        if (!updateTicketQuery.exec()) {
            qDebug() << "恢复航班票数失败";
            personaldb.rollback();
            CustomMessageBox("错误", "恢复航班票数失败！").exec();
            return;
        }
    }else {
        qDebug() << "查询订单航班信息失败";
        personaldb.rollback(); // 事务回滚
        CustomMessageBox("错误", "查询订单航班信息失败！").exec();
        return;
    }

    QString updateSql = "UPDATE order_info SET iscancel=1 WHERE order_num=?";
    QSqlQuery updateQuery(personaldb);
    updateQuery.prepare(updateSql);
    updateQuery.addBindValue(order_num);

    if (updateQuery.exec()) {
        personaldb.commit();
        CustomMessageBox("成功", "订单取消成功！").exec();
        ui->iscancel_lb->setText("订单是否取消：已取消");
        emit signalsBackToStfinfoWithIndex(0);
        this->close();
    } else {
        personaldb.rollback();
        qDebug() << "取消订单失败";
        CustomMessageBox("错误","订单取消失败！").exec();
    }

}

