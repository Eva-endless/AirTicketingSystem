#include "seat.h"
#include "ui_seat.h"
#include"login.h"
#include "pagestatemanager.h"
#include<QButtonGroup>
#include<QSqlQuery>
#include"custommessagebox.h"
SeatWidget::SeatWidget(QWidget *parent,sqlconnection& dbo)
    : QWidget(parent)
    , ui(new Ui::SeatWidget)
    ,db(dbo)
{
    ui->setupUi(this);
    PageStateManager::getInstance()->registerPage(this);
    pearsonaldb=db.getDB();
    passenger_num=LoginWidget::getNum();
    initseat();
}

SeatWidget::~SeatWidget()
{
    delete ui;
}

//加载订单
void SeatWidget::load_userorder(){
    ui->comboBox->clear();
    QDateTime now=QDateTime::currentDateTime();
    passenger_num=passenger_num.trimmed();
    QSqlQuery query(pearsonaldb);
    QString sql = QString("SELECT o.order_num,o.flight_num,f.city_from,f.city_to,f.city_trans,f.time_begin,o.fpassenger_name,o.seat_no,o.seat_type,f.plane_size "
                          "FROM order_info o "
                          "JOIN flight_info f ON o.flight_num=f.flight_no "
                          "JOIN passenger_info p ON o.passenger_num=p.passenger_num "
                          "WHERE o.passenger_num=%1 "
                          "AND o.isfinished=0 "
                          "AND o.iscancel=0 "
                          "AND o.ispaid=1 ").arg(passenger_num);

    //清除残留
    if (pearsonaldb.isOpen()) {
        pearsonaldb.close();
    }
    if (!pearsonaldb.open()) {
        qDebug()<<"数据库连接失败："<<pearsonaldb.lastError().text();
        return;
    }
    if (!query.exec(sql)) {
        qDebug() << "SQL 执行失败：" << query.lastError().text();
        qDebug() << "ODBC 错误码：" << query.lastError().nativeErrorCode();
        return;
    }
    bool isempty=true;
    while(query.next()){
        QString order_num=query.value("order_num").toString();
        QString flight_no=query.value("flight_num").toString();
        QString city_from=query.value("city_from").toString();
        QString city_to=query.value("city_to").toString();
        QString trans_city=query.value("city_trans").toString();
        QString seat_type=query.value("seat_type").toString();
        QString seat=query.value("seat_no").toString();
        QString size=query.value("plane_size").toString();
        QString name=query.value("fpassenger_name").toString();
        QDateTime time_begin=query.value("time_begin").toDateTime();
        int daygap=now.daysTo(time_begin);
        if(daygap>7){
            continue;
        }
        QString trans_info;
        if(trans_city.isEmpty()){
            trans_info="直飞";
        }else{
            trans_info=QString("中转：%1").arg(trans_city);
        }
        QString show=QString("航班%1 | %2\n"
                               "%3 → %4(%5)\n"
                               "起飞：%6\n"
                               "%7：%8"
                               ).arg(flight_no).arg(name)
                           .arg(city_from).arg(city_to)
                           .arg(trans_info)
                           .arg(time_begin.toString("yyyy-MM-dd HH:mm"))
                           .arg(seat_type)
                           .arg(seat.isEmpty()?"未选":seat);
        QString data=QString("%1|%2|%3|%4").arg(flight_no).arg(seat_type).arg(size).arg(order_num);
        ui->comboBox->addItem(show,data);
        isempty=false;
    }
    if(isempty){
        CustomMessageBox("警告","当前没有可选座的订单！").exec();
        ui->Btn_back->click();
    }
}
//设置样式
void SeatWidget::initseat(){
    //设置键
    ui->Btn_sw_a->setProperty("seat_no","S-A");
    ui->Btn_sw_b->setProperty("seat_no","S-B");
    ui->Btn_jj_a->setProperty("seat_no","J_A");
    ui->Btn_jj_b->setProperty("seat_no","J_B");
    ui->Btn_jj_c->setProperty("seat_no","J_C");
    ui->Btn_jj_d->setProperty("seat_no","J_D");
    ui->Btn_jj_e->setProperty("seat_no","J_E");
    //
    sw_seats={ui->Btn_sw_a,ui->Btn_sw_b};
    jj_seats={ui->Btn_jj_a,ui->Btn_jj_b,ui->Btn_jj_c,ui->Btn_jj_d,ui->Btn_jj_e};
    for(auto btn:sw_seats+jj_seats){
        connect(btn, &QPushButton::clicked, this, [=]() {select_seat(btn);});
    }
}
int SeatWidget::toindex(QChar c){
    if(c=='A') return 0;
    if(c=='B') return 1;
    if(c=='C') return 2;
    if(c=='D') return 3;
    if(c=='E') return 4;
    return -1;
}
void SeatWidget::select_seat(QPushButton* btn){
    QString seat=btn->property("seat_no").toString();
    QString available=btn->property("available").toString();
    if(available=="used"){
        btn->setChecked(true);
        CustomMessageBox("警告","该座位已经被选！").exec();
        return;
    }
    if(available=="type"){
        btn->setChecked(true);
        CustomMessageBox("警告","请选择对应舱位的座位！").exec();
        return;
    }
    int row;
    if(seat[0]=='S'){
        row=ui->spinBox_3->value();
    }else{
        row=ui->spinBox_4->value();
    }
    if(selected_seat.isEmpty()){
        selected_seat=QString("%1%2").arg(row).arg(seat[2]);
        qDebug()<<selected_seat;
    }else{
        QString pre_row=selected_seat.mid(0,selected_seat.length()-1);
        if(pre_row==QString::number(row)){
            int pre_x=toindex(selected_seat[selected_seat.length()-1]);
            qDebug()<<pre_x<<" ";
            if(seat[0]=='S'){
                sw_seats[pre_x]->setChecked(false);
                qDebug()<<sw_seats[pre_x]->property("seat_no");
            }else{
                jj_seats[pre_x]->setChecked(false);
                qDebug()<<jj_seats[pre_x]->property("seat_no");
            }
        }
        selected_seat=QString("%1%2").arg(row).arg(seat[2]);
        qDebug()<<selected_seat;
    }
}

void SeatWidget::on_Btn_back_clicked()
{
    emit signalBackToHome();
    this->hide();
    qDebug()<<"back";
    qDebug()<<"*****";
}


//订单设置仅可读

void SeatWidget::on_comboBox_currentIndexChanged(int index)
{
    QString data = ui->comboBox->currentData().toString();
    QStringList list = data.split("|");
    //首次加载list为空
    if (list.size() < 4) {
        qDebug() << "data=" << data << "，split后长度=" << list.size();
        return;
    }
    curr_flight_no=list[0];
    curr_seat_type=list[1];
    curr_size=list[2];
    curr_order=list[3];
    //设置spinbox上下限
    if(curr_size=="大"){
        ui->spinBox_3->setMinimum(1);
        ui->spinBox_4->setMinimum(26);
        ui->spinBox_3->setMaximum(25);
        ui->spinBox_4->setMaximum(66);
    }else{
        ui->spinBox_3->setMinimum(1);
        ui->spinBox_4->setMinimum(16);
        ui->spinBox_3->setMaximum(15);
        ui->spinBox_4->setMaximum(46);
    }
    set_useless();
}
void SeatWidget::set_useless(){
    //清空座位样式
    for(auto btn:sw_seats+jj_seats){
        btn->setChecked(false);
        btn->setProperty("available","");
    }
    int row;
    if(curr_seat_type=="经济舱"){
        row=ui->spinBox_4->value();
        for(auto btn:sw_seats){
            btn->setEnabled(true);
            btn->setCheckable(true);
            btn->setChecked(true);
            btn->setProperty("available","type");
        }
    }else{
        row=ui->spinBox_3->value();
        for(auto btn:jj_seats){
            btn->setEnabled(true);
            btn->setCheckable(true);
            btn->setChecked(true);
            btn->setProperty("available","type");
        }
    }
    //查询对应位置
    QString sql=QString("SELECT seat_no FROM order_info "
                          "WHERE flight_num='%1' AND seat_no LIKE '%2%' AND iscancel=0"
                          ).arg(curr_flight_no).arg(row);
    QSqlQuery q(pearsonaldb);
    q.exec(sql);
    QSet<QString> used;
    while(q.next()){
        QString seat=q.value(0).toString();
        used.insert(seat);
    }
    if(curr_seat_type=="经济舱"){
        for(auto btn:jj_seats){
            QString x=btn->property("seat_no").toString()[2];
            QString seat = QString("%1%2").arg(row).arg(x);
            if (used.contains(seat)) {
                btn->setEnabled(true);
                btn->setCheckable(true);
                btn->setChecked(true);
                //设置为已选
                btn->setProperty("available","used");
            }
        }
    }else{
        for(auto btn:sw_seats){
            QString x=btn->property("seat_no").toString()[2];
            QString seat = QString("%1%2").arg(row).arg(x);
            if (used.contains(seat)) {
                btn->setEnabled(true);
                btn->setCheckable(true);
                btn->setChecked(true);
                //设置为已选
                btn->setProperty("available","used");
            }
        }
    }
}


void SeatWidget::on_Btn_loginregister_clicked()
{
    if (selected_seat.isEmpty()) {
        CustomMessageBox("提示","请先选座！").exec();
        return;
    }

    QSqlQuery q(pearsonaldb);
    q.prepare("UPDATE order_info SET seat_no=? WHERE order_num=?");
    q.addBindValue(selected_seat);
    q.addBindValue(curr_order);

    if (!q.exec()) {
        CustomMessageBox("警告","写入失败").exec();
        return;
    }

    CustomMessageBox("提示","选座成功！").exec();
    selected_seat="";
    load_userorder();
    set_useless();

}


void SeatWidget::on_spinBox_3_valueChanged(int arg1)
{
    set_useless();
}


void SeatWidget::on_spinBox_4_valueChanged(int arg1)
{
    set_useless();
}
