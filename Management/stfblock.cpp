#include "stfblock.h"
#include "ui_stfblock.h"
#include <QSqlQuery>
#include"custommessagebox.h"
StfblockWidget::StfblockWidget(QWidget *parent, sqlconnection& dbo)
    : QWidget(parent)
    , ui(new Ui::StfblockWidget)
    ,db(dbo)
{
    ui->setupUi(this);
    personaldb = db.getDB();

    ui->stackedWidget->setCurrentIndex(0);
    ui->num_lb->hide();
    ui->name_lb->hide();
    ui->id_lb->hide();
    ui->phone_lb->hide();
    ui->passenger_table->hide();

    ui->passenger_table->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->passenger_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->passenger_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->passenger_table->setFocusPolicy(Qt::NoFocus);
    ui->passenger_table->verticalHeader()->setHidden(true);
    ui->passenger_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

}

StfblockWidget::~StfblockWidget()
{
    delete ui;
}

void StfblockWidget::on_Btn_back_clicked()
{
    emit signalsBackToStaff();
    this->close();
    qDebug()<<"back";
    qDebug()<<"*****";
}


void StfblockWidget::on_Btn_search_clicked()
{
    QString search_text = ui->search_le->text().trimmed();

    QString sql1 = "select passenger_num, name, id from passenger_info where phone=?";
    QSqlQuery query1(personaldb);
    query1.prepare(sql1);
    query1.addBindValue(search_text);

    bool isFound = false;

    if (query1.exec() && query1.next()) {
        passenger_num = query1.value(0).toInt();
        passenger_name = query1.value(1).toString();
        passenger_id = query1.value(2).toString();
        phone = search_text;
        isFound = true;
    } else {
        QString sql2 = "select passenger_num, name, phone from passenger_info where id=?";
        QSqlQuery query2(personaldb);
        query2.prepare(sql2);
        query2.addBindValue(search_text);

        if (query2.exec() && query2.next()) {
            passenger_num = query2.value(0).toInt();
            passenger_name = query2.value(1).toString();
            phone = query2.value(2).toString();
            passenger_id = search_text;
            isFound = true;
        }
    }

    if (isFound) {
        qDebug() << "查询到用户编号：" << passenger_num;
    } else {
        CustomMessageBox("失败", "未查询到该用户！").exec();
        ui->num_lb->clear();
        ui->name_lb->clear();
        ui->id_lb->clear();
        ui->phone_lb->clear();
        return;
    }

    ui->num_lb->show();
    ui->name_lb->show();
    ui->id_lb->show();
    ui->phone_lb->show();

    ui->num_lb->setText("用户编号："+QString::number(passenger_num));
    ui->name_lb->setText("姓名："+passenger_name);
    ui->id_lb->setText("身份证："+passenger_id);
    ui->phone_lb->setText("手机号码："+phone);

}


void StfblockWidget::on_Btn_pay_4_clicked()
{
    QString checkSql = "SELECT isblack FROM passenger_info WHERE passenger_num = ?";
    QSqlQuery checkQuery(personaldb);
    checkQuery.prepare(checkSql);
    checkQuery.addBindValue(passenger_num);

    if(!checkQuery.exec()){
        CustomMessageBox("错误", "查询用户状态失败").exec();
        return;
    }
    if(!checkQuery.next()){
        CustomMessageBox("提示", "拉黑失败：未找到该用户！").exec();
        return;
    }

    int currentIsBlack = checkQuery.value(0).toInt();
    if(currentIsBlack == 1){
        CustomMessageBox("提示", "该用户已在黑名单中，无需重复拉黑！").exec();
        passenger_num = -1;
        passenger_name.clear();
        passenger_id.clear();
        phone.clear();
        ui->num_lb->clear();
        ui->name_lb->clear();
        ui->id_lb->clear();
        ui->phone_lb->clear();
        ui->num_lb->hide();
        ui->name_lb->hide();
        ui->id_lb->hide();
        ui->phone_lb->hide();
        return;
    }

    QString sql = "update passenger_info set isblack=1 where passenger_num=?";
    QSqlQuery query(personaldb);
    query.prepare(sql);
    query.addBindValue(passenger_num);

    if(query.exec()){
        if(query.numRowsAffected() > 0){
            CustomMessageBox("提示", "用户已成功拉黑！").exec();
        }else{
            CustomMessageBox("提示", "拉黑失败：未找到该用户！").exec();
        }
        passenger_num = -1;
        passenger_name.clear();
        passenger_id.clear();
        phone.clear();
        ui->num_lb->clear();
        ui->name_lb->clear();
        ui->id_lb->clear();
        ui->phone_lb->clear();
        ui->num_lb->hide();
        ui->name_lb->hide();
        ui->id_lb->hide();
        ui->phone_lb->hide();
    }else{
        CustomMessageBox("错误", "拉黑失败").exec();
        qDebug() << "SQL错误";
    }

}


void StfblockWidget::on_Btn_pay_3_clicked()
{
    ui->stackedWidget->setCurrentIndex(1);
    ui->passenger_table->setRowCount(0);

    QString sql = "select passenger_num, name, id, phone from passenger_info where isblack=1";
    QSqlQuery query(personaldb);
    query.prepare(sql);

    if(!query.exec()){
        CustomMessageBox("错误", "查询黑名单失败").exec();
        return;
    }

    int row = 0;
    while(query.next()){
        ui->passenger_table->insertRow(row);
        ui->passenger_table->setItem(row, 0, new QTableWidgetItem(query.value(0).toString()));
        ui->passenger_table->setItem(row, 1, new QTableWidgetItem(query.value(1).toString()));
        ui->passenger_table->setItem(row, 2, new QTableWidgetItem(query.value(2).toString()));
        ui->passenger_table->setItem(row, 3, new QTableWidgetItem(query.value(3).toString()));
        row++;
    }
    if(row == 0){
        CustomMessageBox("提示", "当前黑名单暂无用户！").exec();
        return;
    }

    ui->passenger_table->show();
}


void StfblockWidget::on_Btn_pay_2_clicked()
{
    ui->stackedWidget->setCurrentIndex(0);
    passenger_num = -1;
    passenger_name.clear();
    passenger_id.clear();
    phone.clear();
    ui->num_lb->clear();
    ui->name_lb->clear();
    ui->id_lb->clear();
    ui->phone_lb->clear();
    ui->num_lb->hide();
    ui->name_lb->hide();
    ui->id_lb->hide();
    ui->phone_lb->hide();
}


void StfblockWidget::on_Btn_pay_clicked()
{
    int selectedRow = ui->passenger_table->currentRow();
    if (selectedRow < 0) {
        CustomMessageBox("提示", "请先选中一行用户数据！").exec();
        return;
    }
    QTableWidgetItem *passengerNumItem = ui->passenger_table->item(selectedRow, 0);

    if (!passengerNumItem) {
        CustomMessageBox("提示", "选中行的用户编号消失！").exec();
        return;
    }

    un_passenger_num = passengerNumItem->text().toInt();

    QString checkSql = "SELECT isblack FROM passenger_info WHERE passenger_num = ?";
    QSqlQuery checkQuery(personaldb);
    checkQuery.prepare(checkSql);
    checkQuery.addBindValue(un_passenger_num);

    if(!checkQuery.exec()){
        CustomMessageBox("错误", "查询用户状态失败").exec();
        return;
    }

    if(!checkQuery.next()){
        CustomMessageBox("提示", "解冻失败：未找到该用户！").exec();
        return;
    }

    int currentIsBlack = checkQuery.value(0).toInt();
    if(currentIsBlack == 0){
        CustomMessageBox("提示", "该用户未在黑名单中，无需解冻！").exec();
        return;
    }

    QString updateSql = "UPDATE passenger_info SET isblack=0 WHERE passenger_num=?";
    QSqlQuery updateQuery(personaldb);
    updateQuery.prepare(updateSql);
    updateQuery.addBindValue(un_passenger_num);

    if(updateQuery.exec()){
        if(updateQuery.numRowsAffected() > 0){
            CustomMessageBox("提示", "用户已成功解冻！").exec();
            un_passenger_num = -1;
            ui->Btn_pay_3->click();
        }else{
            CustomMessageBox("提示", "解冻失败：未找到该用户！").exec();
        }
    }else{
        CustomMessageBox("错误", "解冻失败").exec();

    }
}


void StfblockWidget::on_Btn_search_2_clicked()
{
    QString search_text = ui->search_le_2->text().trimmed();
    ui->passenger_table->setRowCount(0);

    QString sql1 = "select passenger_num, name, id from passenger_info where phone=? and isblack=1";
    QSqlQuery query1(personaldb);
    query1.prepare(sql1);
    query1.addBindValue(search_text);

    bool isFound = false;

    if (query1.exec() && query1.next()) {
        un_passenger_num = query1.value(0).toInt();
        un_passenger_name = query1.value(1).toString();
        un_passenger_id = query1.value(2).toString();
        un_phone = search_text;
        isFound = true;
    } else {
        QString sql2 = "select passenger_num, name, phone from passenger_info where id=? and isblack=1";
        QSqlQuery query2(personaldb);
        query2.prepare(sql2);
        query2.addBindValue(search_text);

        if (query2.exec() && query2.next()) {
            un_passenger_num = query2.value(0).toInt();
            un_passenger_name = query2.value(1).toString();
            un_phone = query2.value(2).toString();
            un_passenger_id = search_text;
            isFound = true;
        }
    }

    if (isFound) {
        qDebug() << "查询到用户编号：" << un_passenger_num;
        ui->passenger_table->insertRow(0);
        ui->passenger_table->setItem(0, 0, new QTableWidgetItem(QString::number(un_passenger_num)));
        ui->passenger_table->setItem(0, 1, new QTableWidgetItem(un_passenger_name));
        ui->passenger_table->setItem(0, 2, new QTableWidgetItem(un_passenger_id));
        ui->passenger_table->setItem(0, 3, new QTableWidgetItem(un_phone));
        ui->passenger_table->show();
    } else {
        CustomMessageBox("警告","未查询到该冻结用户！（用户可能未被冻结）").exec();
        ui->Btn_pay_3->click();
    }
}

