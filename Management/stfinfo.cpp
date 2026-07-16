#include "stfinfo.h"
#include "ui_stfinfo.h"
#include <QSqlQueryModel>
#include <QDebug>
#include <QRegularExpressionValidator>
#include <custommessagebox.h>

StfinfoWidget::StfinfoWidget(QWidget *parent, sqlconnection& dbo)
    : QWidget(parent)
    , ui(new Ui::StfinfoWidget)
    , db(dbo)
{
    ui->setupUi(this);
    personaldb = db.getDB();
    this->stfin2w=new Stfinfo2Widget();
    ui->stackedWidget->setCurrentIndex(0);

    ui->info_table->hide();
    ui->info_table->verticalHeader()->setVisible(false);
    ui->info_table->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->info_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->info_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->info_table->setFocusPolicy(Qt::NoFocus);
    ui->info_table->clearContents();
    ui->info_table->setRowCount(0);

    ui->flight_table->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->flight_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->flight_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->flight_table->setFocusPolicy(Qt::NoFocus);
    ui->flight_table->clearContents();
    ui->flight_table->setRowCount(0);

    connect(stfin2w, &Stfinfo2Widget::signalsBackToStfinfoWithIndex, this, &StfinfoWidget::handleBackToStfinfoWithIndex);


    QString todayStr = QDate::currentDate().toString("yyyy-MM-dd");
    ui->search_le_2->setText(todayStr);
    QRegularExpression dateRegExp("^\\d{4}-(0[1-9]|1[0-2])-(0[1-9]|[12]\\d|3[01])$");
    ui->search_le_2->setValidator(new QRegularExpressionValidator(dateRegExp, this));

    selectedSeatType = "经济舱";
    isChangeTicket = true;
    Price = 0.0;
    cancel_price_go = 0.0;
    passenger_num = 0;


}

StfinfoWidget::~StfinfoWidget()
{
    delete ui;
    delete stfin2w;
}

void StfinfoWidget::on_Btn_back_clicked()
{   
    int currentIdx = ui->stackedWidget->currentIndex();
    if(currentIdx == 0){
        emit signalsBackToStaff();
        this->close();
        qDebug()<<"back";
        qDebug()<<"*****";
    }else if(currentIdx == 1){
        ui->stackedWidget->setCurrentIndex(2);
        ui->info_table->clearContents();
        ui->info_table->setRowCount(0);
        ui->Btn_search->show();
        ui->search_le->show();
    }else{
        ui->stackedWidget->setCurrentIndex(0);
        ui->flight_table->clearContents();
        ui->flight_table->setRowCount(0);
        ui->Btn_search_2->show();
        ui->search_le_2->show();
    }
}


void StfinfoWidget::on_Btn_search_clicked()
{
    ui->info_table->show();
    search_text = ui->search_le->text().trimmed();

    ui->info_table->clearContents();
    ui->info_table->setRowCount(0);

    bool isFound = false;
    QString sql1 = "select passenger_num, name from passenger_info where phone=?";
    QSqlQuery query1(personaldb);
    query1.prepare(sql1);
    query1.addBindValue(search_text);

    if (query1.exec() && query1.next()) {
        passenger_num = query1.value(0).toInt();
        passenger_name = query1.value(1).toString();
        isFound = true;
    } else {
        QString sql2 = "select passenger_num, name from passenger_info where id=?";
        QSqlQuery query2(personaldb);
        query2.prepare(sql2);
        query2.addBindValue(search_text);

        if (query2.exec() && query2.next()) {
            passenger_num = query2.value(0).toInt();
            passenger_name = query2.value(1).toString();
            isFound = true;
        }
    }

    if (isFound) {
        qDebug() << "查询到乘客编号：" << passenger_num;
    } else {
        CustomMessageBox("失败", "未查询到该用户！").exec();
        ui->info_table->clearContents();
        ui->label_3->setText("用户名：");
        return;
    }

    ui->label_3->setText("用户名："+passenger_name);
    //表格显示
    QString sql = R"(
        select
            oi.order_num,
            oi.flight_num,
            oi.fpassenger_name,
            oi.fpassenger_id,
            fi.city_from,
            fi.city_to,
            oi.isfinished,
            oi.ispaid,
            oi.iscancel
        from order_info oi
        inner join flight_info fi
            on oi.flight_num = fi.flight_no
        where oi.passenger_num=?
    )";

    QSqlQuery query(personaldb);
    query.prepare(sql);
    query.addBindValue(passenger_num);

    if (!query.exec()) {
        qDebug() << "查询失败";
        CustomMessageBox("失败", "查询订单失败").exec();
        return;
    }

    ui->info_table->setRowCount(0);

    int row = 0;
    while (query.next()) {
        ui->info_table->insertRow(row);
        ui->info_table->setItem(row, 0, new QTableWidgetItem(query.value(0).toString()));
        ui->info_table->setItem(row, 1, new QTableWidgetItem(query.value(1).toString()));
        ui->info_table->setItem(row, 2, new QTableWidgetItem(query.value(2).toString()));
        ui->info_table->setItem(row, 3, new QTableWidgetItem(query.value(3).toString()));
        ui->info_table->setItem(row, 4, new QTableWidgetItem(query.value(4).toString()));
        ui->info_table->setItem(row, 5, new QTableWidgetItem(query.value(5).toString()));
        QString str;
        if(query.value(6).toString()=="1"){
            str="是";
        }else{
            str="否";
        }
        ui->info_table->setItem(row, 6, new QTableWidgetItem(str));
        if(query.value(7).toString()=="1"){
            str="是";
        }else{
            str="否";
        }
        ui->info_table->setItem(row, 7, new QTableWidgetItem(str));
        if(query.value(8).toString()=="1"){
            str="是";
        }else{
            str="否";
        }
        ui->info_table->setItem(row, 8, new QTableWidgetItem(str));
        row++;
    }

    if (row == 0) {
        CustomMessageBox("提示", "暂无行程").exec();
    }
}

void StfinfoWidget::on_Btn_change_clicked()
{
    int currentIdx = ui->stackedWidget->currentIndex();

    switch(currentIdx){
        case 0: {
            int selectedRow = ui->info_table->currentRow();
            if (selectedRow < 0) {
                CustomMessageBox("提示", "请先选中一行订单数据！").exec();
                return;
            }
            QTableWidgetItem *orderItem = ui->info_table->item(selectedRow, 0);
            QTableWidgetItem *flightItem = ui->info_table->item(selectedRow, 1);

            if (!orderItem || !flightItem) {
                CustomMessageBox("提示", "选中行的订单号/航班号缺失！").exec();
                return;
            }

            order_num = orderItem->text();
            flight_num = flightItem->text();

            selectedName = ui->info_table->item(selectedRow, 2)->text();
            selectedId = ui->info_table->item(selectedRow, 3)->text();

            city_from = ui->info_table->item(selectedRow, 4)->text();
            city_to = ui->info_table->item(selectedRow, 5)->text();

            QString is_cancel = ui->info_table->item(selectedRow, 8)->text();
            QString is_finished = ui->info_table->item(selectedRow, 8)->text();

            if(is_cancel == "是"){
                CustomMessageBox("警告", "该订单已取消，无法修改！").exec();
                return;
            }else if(is_finished == "是"){
                CustomMessageBox("警告", "该订单已完成，无法修改！").exec();
                return;
            }

            stfin2w->setSelectedOrder(order_num, flight_num);
            this->hide();
            qDebug()<<"stfinfo2";
            qDebug()<<"*****";
            stfin2w->show();
            break;
        }

        case 2:{
            int selectedRow2 = ui->flight_table->currentRow();
            if (selectedRow2 < 0) {
                CustomMessageBox("提示", "请先选中一行航班！").exec();
                return;
            }
            QTableWidgetItem *flightItem = ui->flight_table->item(selectedRow2, 0);
            if (!flightItem) {
                CustomMessageBox("提示", "选中行的航班号缺失！").exec();
                return;
            }
            flight_num_change = flightItem->text();

            if (flight_num_change == "") {
                CustomMessageBox("提示", "航班号查询错误！").exec();
                qDebug() << "无法获取改签航班号";
                return;
            }
            if(flight_num == flight_num_change){
                CustomMessageBox("错误", "改签不可选择原航班！").exec();
                return;
            }
            QSqlQuery priceQuery(personaldb);

            priceQuery.prepare("select price, vip_price, cancel_price, plane_size from flight_info where flight_no = ?");
            priceQuery.addBindValue(flight_num_change);

            if (!priceQuery.exec() || !priceQuery.next()) {
                CustomMessageBox("错误", "查询航班信息失败").exec();
                return;
            }

            // 1. 缓存舱位价格和改签费
            economyPrice = priceQuery.value(0).toDouble();
            businessPrice = priceQuery.value(1).toDouble();
            cancel_price_go = priceQuery.value(2).toDouble();
            QString planeSize = priceQuery.value(3).toString().toUpper();

            totalAirportFuel = 0.0;
            if (planeSize == "大") {
                totalAirportFuel = 120.0;
            } else if (planeSize == "中") {
                totalAirportFuel = 70.0;
            } else {
                CustomMessageBox("提示", "未知飞机类型，按中飞机费用计算").exec();
                totalAirportFuel = 70.0;
            }
            ui->stackedWidget->setCurrentIndex(1);
            ui->seat_rb->setText(QString("经济舱：¥%1（含机建燃油费：¥%2）").arg(economyPrice, 0, 'f', 2).arg(totalAirportFuel, 0, 'f', 2));
            ui->vip_seat_rb->setText(QString("商务舱：¥%1（含机建燃油费：¥%2）").arg(businessPrice, 0, 'f', 2).arg(totalAirportFuel, 0, 'f', 2));
            ui->label_5->setText(QString("改签费用：¥%1").arg(cancel_price_go, 0, 'f', 2));

            break;
        }

        case 1:{

            if(ui->seat_rb->isChecked()){
                selectedSeatType = "经济舱";
            }else if(ui->vip_seat_rb->isChecked()){
                selectedSeatType = "商务舱";
            }else{
                CustomMessageBox("提示", "请选择座位类型（经济舱/商务舱）！").exec();
                return;
            }

            if (selectedName.isEmpty() || selectedId.isEmpty()) {
                QString sql = "select fpassenger_name, fpassenger_id from order_info where order_num=?";
                QSqlQuery query(personaldb);
                query.prepare(sql);
                query.addBindValue(order_num);
                if (query.exec() && query.next()) {
                    selectedName = query.value(0).toString();
                    selectedId = query.value(1).toString();
                } else {
                    CustomMessageBox("提示", "未查询到乘机人信息！").exec();
                    return;
                }
            }

            if (!personaldb.transaction()) {
                CustomMessageBox("错误", "系统繁忙，无法创建改签订单！").exec();
                return;
            }

            // 查询改签航班价格和改签费
            QString flightSql;
            if(selectedSeatType == "经济舱"){
                flightSql = "select price, cancel_price from flight_info where flight_no = ?";
            }else{
                flightSql = "select vip_price, cancel_price from flight_info where flight_no = ?";
            }

            QSqlQuery flightQuery(personaldb);
            flightQuery.prepare(flightSql);
            flightQuery.addBindValue(flight_num_change);
            if (!flightQuery.exec() || !flightQuery.next()) {
                qDebug() << "无法查询座位价格";
                personaldb.rollback();
                CustomMessageBox("错误", "查询改签航班价格失败！").exec();
                return;
            }
            Price = flightQuery.value(0).toDouble();
            cancel_price_go = flightQuery.value(1).toDouble();

            // 校验是否重复购票
            if (isDuplicateTicket(flight_num_change, selectedId)) {
                CustomMessageBox("付款失败", "重复购票！不可改签").exec();
                personaldb.rollback();
                return;
            }


            QString getOldOrderSql = "select order_num, flight_num, seat_type from order_info where order_num=? and iscancel=0 limit 1";
            QSqlQuery oldOrderQuery(personaldb);
            oldOrderQuery.prepare(getOldOrderSql);
            oldOrderQuery.addBindValue(order_num); // 用选中的订单号精准查询
            if (!oldOrderQuery.exec() || !oldOrderQuery.next()) {
                CustomMessageBox("提示", "未查询到可改签的原订单").exec();
                personaldb.rollback();
                return;
            }
            order_num = oldOrderQuery.value(0).toString();
            flight_num = oldOrderQuery.value(1).toString();
            QString originalSeatType = oldOrderQuery.value(2).toString();

            // 恢复原航班票数
            if (!updateFlightTicketCount(flight_num, originalSeatType, 1)) {
                CustomMessageBox("错误", "原航班票数恢复失败！").exec();
                personaldb.rollback();
                return;
            }
            qDebug() << "改签：原航班" << flight_num << "票数+1";
            // 取消原订单
            QString cancelOldOrderSql = "UPDATE order_info SET iscancel=1 WHERE order_num=?";
            QSqlQuery cancelQuery(personaldb);
            cancelQuery.prepare(cancelOldOrderSql);
            cancelQuery.addBindValue(order_num);
            if (!cancelQuery.exec()) {
                updateFlightTicketCount(flight_num, originalSeatType, -1);
                personaldb.rollback();
                CustomMessageBox("错误", "原订单取消失败").exec();
                return;
            }
           // 插入新的改签订单
            QString insertSql = R"(
                insert into order_info(
                    passenger_num,
                    flight_num,
                    price,
                    isfinished,
                    seat_type,
                    seat_no,
                    ispaid,
                    iscancel,
                    fpassenger_name,
                    fpassenger_id,
                    ischange,
                    cancel_price
                ) values(?,?,?,0,?,0,1,0,?,?,?,?)
            )";
            QSqlQuery InsertQuery(personaldb);
            InsertQuery.prepare(insertSql);
            InsertQuery.addBindValue(passenger_num);
            InsertQuery.addBindValue(flight_num_change);
            InsertQuery.addBindValue(Price);
            InsertQuery.addBindValue(selectedSeatType);
            InsertQuery.addBindValue(selectedName);
            InsertQuery.addBindValue(selectedId);
            InsertQuery.addBindValue(isChangeTicket?1:0);
            InsertQuery.addBindValue(cancel_price_go);

            if (!InsertQuery.exec()) {
                qDebug() << "改签订单创建失败";
                updateFlightTicketCount(flight_num, originalSeatType, -1);
                QSqlQuery rollbackCancelQuery(personaldb);
                rollbackCancelQuery.prepare("UPDATE order_info SET iscancel=0 WHERE order_num=?");
                rollbackCancelQuery.addBindValue(order_num);
                rollbackCancelQuery.exec();

                personaldb.rollback();
                CustomMessageBox("错误", "改签订单创建失败！").exec();
                return;
            }

            if (!updateFlightTicketCount(flight_num_change, selectedSeatType, -1)) {
                CustomMessageBox("错误", "新航班票数更新失败，可能票数不足！").exec();
                personaldb.rollback();
                return;
            }

            if (personaldb.commit()) {
                CustomMessageBox("成功", "改签成功！").exec();
                ui->flight_table->setRowCount(0);
                on_Btn_search_2_clicked();
            } else {
                personaldb.rollback();
                CustomMessageBox("错误", "改签提交失败，请重试！").exec();
            }
            break;
        }
    }
}

void StfinfoWidget::handleBackToStfinfoWithIndex(int idx)
{
    this->show();
    ui->stackedWidget->setCurrentIndex(idx);
    if(idx==0){
        ui->Btn_search->click();
    }
}

void StfinfoWidget::on_Btn_search_2_clicked()
{
    ui->flight_table->show();
    QString search = ui->search_le_2->text().trimmed();

    ui->flight_table->clearContents();
    ui->flight_table->setRowCount(0);

    QDateTime search_date = QDateTime::fromString(search, "yyyy-MM-dd");
    if (!search_date.isValid()) {
        CustomMessageBox("错误", "日期格式错误！请输入yyyy-MM-dd格式的日期").exec();
        return;
    }

    QDate today = QDate::currentDate();
    if (search_date.date() < today) {
        CustomMessageBox("提示", "查询日期不能早于今天！").exec();
        return; // 终止查询
    }

    QDateTime startOfDay = search_date;
    QDateTime endOfDay = search_date.addDays(1).addSecs(-1);

    QString sql = "select flight_no, airport_from, airport_to, time_begin, time_end, isTrans, price from flight_info where time_begin>=? and time_begin<=? and city_from=? and city_to=?";

    QSqlQuery query(personaldb);
    query.prepare(sql);
    query.addBindValue(startOfDay);
    query.addBindValue(endOfDay);
    query.addBindValue(city_from);
    query.addBindValue(city_to);

    if (!query.exec()) {
        qDebug() << "查询失败";
        CustomMessageBox("失败", "航班查询失败").exec();
        return;
    }

    int row = 0;
    while (query.next()) {
        ui->flight_table->insertRow(row);
        ui->flight_table->setItem(row, 0, new QTableWidgetItem(query.value(0).toString()));
        ui->flight_table->setItem(row, 1, new QTableWidgetItem(query.value(1).toString()));
        ui->flight_table->setItem(row, 2, new QTableWidgetItem(query.value(2).toString()));
        ui->flight_table->setItem(row, 3, new QTableWidgetItem(query.value(3).toString()));
        ui->flight_table->setItem(row, 4, new QTableWidgetItem(query.value(4).toString()));
        ui->flight_table->setItem(row, 5, new QTableWidgetItem(query.value(5).toString()));
        ui->flight_table->setItem(row, 6, new QTableWidgetItem(query.value(6).toString()));
        row++;
    }

    if (row == 0) {
        CustomMessageBox("提示", "暂无可改签行程").exec();
    }
}

bool StfinfoWidget::updateFlightTicketCount(const QString& flightNo, const QString& seatType, int changeAmount)
{
    if (!db.isConnected()) {
        qDebug() << "数据库未连接，无法更新票数";
        return false;
    }

    QString checkSql;
    if (seatType == "经济舱") {
        checkSql = "SELECT ticket FROM flight_info WHERE flight_no = ?";
    } else if (seatType == "商务舱") {
        checkSql = "SELECT vip_ticket FROM flight_info WHERE flight_no = ?";
    } else {
        qDebug() << "无效的座位类型：" << seatType;
        return false;
    }

    QSqlQuery checkQuery(personaldb);
    checkQuery.prepare(checkSql);
    checkQuery.addBindValue(flightNo);
    if (!checkQuery.exec() || !checkQuery.next()) {
        qDebug() << "查询航班当前票数失败";
        return false;
    }

    int currentTicket = checkQuery.value(0).toInt();
    if (currentTicket + changeAmount < 0) {
        qDebug() << "航班" << flightNo << "票数不足，当前：" << currentTicket << "，需变化：" << changeAmount;
        return false; //票数不足，返回失败
    }

    QString sql;
    if (seatType == "经济舱") {
        sql = "update flight_info set ticket = ticket+? where flight_no = ? and ticket+? >= 0";
    } else if (seatType == "商务舱") {
        sql = "update flight_info set vip_ticket = vip_ticket+? where flight_no=? and vip_ticket+? >= 0";
    } else {
        qDebug() << "无效的座位类型：" << seatType;
        return false;
    }

    QSqlQuery query(personaldb);
    query.prepare(sql);
    query.addBindValue(changeAmount);
    query.addBindValue(flightNo);
    query.addBindValue(changeAmount);

    if (!query.exec()) {
        qDebug() << "更新航班票数失败";
        return false;
    }

    qDebug() << "成功更新航班" << flightNo << seatType << "票数，变化量：" << changeAmount;
    return true;
}


bool StfinfoWidget::isDuplicateTicket(const QString& flightNo, const QString& passengerId)
{
    QString sql = R"(
        SELECT COUNT(*)
        FROM order_info
        WHERE flight_num = ?
          AND fpassenger_id = ?
          AND iscancel = 0;
    )";

    QSqlQuery query(personaldb);
    query.prepare(sql);
    query.addBindValue(flightNo);
    query.addBindValue(passengerId);

    if (!query.exec() || !query.next()) {
        qDebug() << "重复购票校验失败";
        CustomMessageBox("警告", "校验订单状态失败，请重试！").exec();
        return true;
    }

    //若查询结果大于0:重复购票
    return query.value(0).toInt() > 0;
}

