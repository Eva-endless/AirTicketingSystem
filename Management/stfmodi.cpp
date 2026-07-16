#include "stfmodi.h"
#include "ui_stfmodi.h"
#include<QButtonGroup>
#include<QHBoxLayout>
#include<QLineEdit>
#include<QLabel>
#include<QDateTime>
#include"custommessagebox.h"
StfmodiWidget::StfmodiWidget(QWidget *parent,sqlconnection& dbo)
    : QWidget(parent)
    , ui(new Ui::StfmodiWidget)
    , btnGroup(new QButtonGroup(this))
    ,db(dbo)
{

    ui->setupUi(this);
    personaldb=db.getDB();

    ui->Flighttable->resizeColumnsToContents();
    ui->Flighttable->resizeRowsToContents();
    ui->Flighttable_2->resizeColumnsToContents();
    ui->Flighttable_2->resizeRowsToContents();
    ui->Flighttable_3->resizeColumnsToContents();
    ui->Flighttable_2->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->Flighttable_3->resizeRowsToContents();

    QDate today=QDate::currentDate();
    ui->Btn_search_3->setDate(today);
    /*ui->Btn_search_3->setMinimumDate(today);*/
    connect(ui->Btn_search_3,&QDateTimeEdit::dateChanged,this,[this,today](const QDate &selectedDate){
        if(selectedDate <today){
            CustomMessageBox("警告","不能选择当前日期之前的日期!").exec();
            ui->Btn_search_3->setDate(today);
        }
    });
    ui->Btn_add->setCheckable(true);
    ui->Btn_delete->setCheckable(true);
    ui->Btn_delay->setCheckable(true);
    btnGroup->addButton(ui->Btn_add,0);
    btnGroup->addButton(ui->Btn_delete,1);
    btnGroup->addButton(ui->Btn_delay,2);
    btnGroup->setExclusive(true);

    connect(btnGroup,QOverload<QAbstractButton *>::of(&QButtonGroup::buttonClicked),
            this,[this](QAbstractButton *btn){
                ui->stackedWidget->hide();
                if(btn==ui->Btn_add){
                    updateFormByType(0);
                } else if(btn==ui->Btn_delete){
                    updateFormByType(1);
                } else if(btn==ui->Btn_delay){
                    updateFormByType(2);
                }
            });
    updateFormByType(4);
}

void StfmodiWidget::updateFormByType(int type)
{
    if(type==4){
        btnGroup->setExclusive(false);
        ui->Btn_add->setChecked(false);
        ui->Btn_delete->setChecked(false);
        ui->Btn_delay->setChecked(false);
        btnGroup->setExclusive(true);
        ui->stackedWidget->hide();
        ui->Btn_add_2->setVisible(false);
        ui->Btn_delete_2->setVisible(false);
        ui->Btn_delay_2->setVisible(false);
        ui->Btn_search_1->setVisible(false);
        ui->Btn_search_2->setVisible(false);
        ui->Btn_search_3->setVisible(false);
        ui->Btn_search_4->setVisible(false);
        ui->Btn_search_5->setVisible(false);
    }
    if(type==0){
        ui->stackedWidget->show();
        ui->stackedWidget->setCurrentIndex(0);
        ui->Btn_add->setChecked(true);
        ui->Btn_delete->setChecked(false);
        ui->Btn_delay->setChecked(false);
        ui->Btn_add_2->setVisible(true);
        ui->Btn_delete_2->setVisible(false);
        ui->Btn_delay_2->setVisible(false);
        ui->Btn_search_1->setVisible(false);
        ui->Btn_search_2->setVisible(false);
        ui->Btn_search_3->setVisible(false);
        ui->Btn_search_4->setVisible(false);
        ui->Btn_search_5->setVisible(false);
    }
    if(type==1){
        ui->stackedWidget->show();
        ui->stackedWidget->setCurrentIndex(1);
        ui->Btn_delete->setChecked(true);
        ui->Btn_add->setChecked(false);
        ui->Btn_delay->setChecked(false);
        ui->Btn_add_2->setVisible(false);
        ui->Btn_delete_2->setVisible(true);
        ui->Btn_delay_2->setVisible(false);
        ui->Btn_search_1->setVisible(true);
        ui->Btn_search_2->setVisible(true);
        ui->Btn_search_3->setVisible(true);
        ui->Btn_search_4->setVisible(true);
        ui->Btn_search_5->setVisible(true);
    }
    if(type==2){
        ui->stackedWidget->show();
        ui->stackedWidget->setCurrentIndex(2);
        ui->Btn_delay->setChecked(true);
        ui->Btn_add->setChecked(false);
        ui->Btn_delete->setChecked(false);
        ui->Btn_add_2->setVisible(false);
        ui->Btn_delete_2->setVisible(false);
        ui->Btn_delay_2->setVisible(true);
        ui->Btn_search_1->setVisible(true);
        ui->Btn_search_2->setVisible(true);
        ui->Btn_search_3->setVisible(true);
        ui->Btn_search_4->setVisible(true);
        ui->Btn_search_5->setVisible(true);
    }
}

StfmodiWidget::~StfmodiWidget()
{
    delete ui;
}

void StfmodiWidget::on_Btn_back_clicked()
{
    updateFormByType(4);
    emit signalsBackToStaff();
    this->close();
    qDebug()<<"back";
    qDebug()<<"*****";
}


void StfmodiWidget::on_Btn_addFlight_clicked()
{
    QTableWidget *table=ui->Flighttable;
    int newRow=table->rowCount();
    table->insertRow(newRow);
}

void StfmodiWidget::closeEvent(QCloseEvent *event)
{
    ui->Flighttable->clearContents();
    ui->Flighttable->setRowCount(0);
    event->accept();
}


void StfmodiWidget::on_Btn_add_2_clicked()
{
    QTableWidget* table=ui->Flighttable;
    QList<QTableWidgetItem*> selected=table->selectedItems();
    if (selected.isEmpty()) {
        CustomMessageBox("警告","请先选中目标行的任一单元格！").exec();
        return;
    }

    //获取数据
    auto safeItem = [&](int r, int c) {
        QTableWidgetItem *it = table->item(r, c);
        return it ? it->text() : "";
    };

    int row=selected.first()->row(); // 获取选中行的行号
    QString flight_no=safeItem(row, 0).trimmed(); //航班号
    QString time_begin=safeItem(row, 1);//出发时间
    QString time_end=safeItem(row, 4);//到达时间
    QString city_from=safeItem(row, 5).trimmed();//出发城市
    QString city_to=safeItem(row, 7).trimmed();//到达城市
    QString airport_from=safeItem(row, 8).trimmed();//出发机场
    QString airport_to=safeItem(row, 10).trimmed();//到达机场
    QString vip_price=safeItem(row,11).trimmed();//商务票价
    QString price=safeItem(row, 12).trimmed();//经济票价
    QString plane_size=safeItem(row, 13).trimmed();//飞机类型
    QString company=safeItem(row, 14).trimmed();//航空公司
    //判断是否中转
    QString trans_begin=safeItem(row, 2);//中转到达时间
    QString trans_end=safeItem(row, 3);//中转出发时间
    QString city_trans=safeItem(row, 6).trimmed();//中转城市
    QString airport_trans=safeItem(row, 9).trimmed();//中转机场
    //判断数据是否为空
    if(flight_no.isEmpty()){
        CustomMessageBox("警告","请输入航班号！").exec();
        return;
    }
    if(time_begin.isEmpty()||time_end.isEmpty()){
        CustomMessageBox("警告","请输入出发/到达时间！").exec();
        return;
    }
    if(city_from.isEmpty()||city_to.isEmpty()||airport_from.isEmpty()||airport_to.isEmpty()){
        CustomMessageBox("警告","请输入出发/到达的城市/机场！").exec();
        return;
    }
    if(vip_price.isEmpty()||price.isEmpty()){
        CustomMessageBox("警告","请输入各舱位的价格！").exec();
        return;
    }
    if(plane_size.isEmpty()){
        CustomMessageBox("警告","请输入飞机的型号！").exec();
        return;
    }
    if(company.isEmpty()){
        CustomMessageBox("警告","请输入航空公司！").exec();
        return;
    }
    //中转
    bool istrans;
    if(trans_begin.isEmpty()&&trans_end.isEmpty()&&city_trans.isEmpty()&&airport_trans.isEmpty()){
        istrans=false;
    }else{
        istrans=true;
    }
    if(istrans&&(trans_begin.isEmpty()||trans_end.isEmpty()||city_trans.isEmpty()||airport_trans.isEmpty())){
        CustomMessageBox("警告","请输入完整的中转信息！").exec();
        return;
    }
    //判断输入是否合理
    bool isvalid;
    QDateTime begin = QDateTime::fromString(time_begin, "yyyy-MM-dd HH:mm");
    QDateTime end=QDateTime::fromString(time_end,"yyyy-MM-dd HH:mm");
    isvalid=begin.isValid()&&end.isValid();
    QDateTime trans1;
    QDateTime trans2;
    if(istrans){
        trans1=QDateTime::fromString(trans_begin,"yyyy-MM-dd HH:mm");
        trans2=QDateTime::fromString(trans_end,"yyyy-MM-dd HH:mm");
        isvalid=isvalid&&trans1.isValid()&&trans2.isValid();
    }
    if (isvalid) {
        qDebug() << "转换成功（原始格式）：" << begin;
    } else {
        CustomMessageBox("警告","请按2025-01-01 14:30格式输入时间！").exec();
        return;
        qDebug() << "转换失败（格式不匹配或时间无效）";
    }
    if(begin<QDateTime::currentDateTime()){
        CustomMessageBox("警告","出发时间不得早于当前时间！").exec();
        return;
    }
    if(begin>end){
        CustomMessageBox("警告","到达时间不得早于出发时间！").exec();
        return;
    }
    if(istrans){
        if(trans1>trans2){
            CustomMessageBox("警告","中转出发时间不得早于中转到达时间！").exec();
            return;
        }
        if(trans1<begin){
            CustomMessageBox("警告","中转到达时间不得早于出发时间！").exec();
            return;
        }
        if(trans2>end){
            CustomMessageBox("警告","到达时间不得早于中转出发时间！").exec();
            return;
        }
    }
    int vip=vip_price.toInt();
    int common=price.toInt();
    if(vip<=0||common<=0||vip<=common){
        CustomMessageBox("警告","请输入合理的票价！").exec();
        return;
    }
    if(plane_size!="大"&&plane_size!="中"){
        CustomMessageBox("警告","飞机型号只能为大或者中！").exec();
        return;
    }

    //存入数据库
    if(!db.isConnected()){
        qDebug()<<"请检查连接！";
        return;
    }
    //检查航班号是否存在
    QString no_sql="SELECT flight_no FROM flight_info WHERE flight_no=? ";
    QSqlQuery no_query(personaldb);
    no_query.prepare(no_sql);
    no_query.addBindValue(flight_no);
    if(!no_query.exec()){
        qDebug()<<"SQL执行失败";
        CustomMessageBox("警告","SQL执行失败！").exec();
        return ;
    }
    if(no_query.next()){
        CustomMessageBox("警告","该航班号已经存在！").exec();
        return ;
    }
    QString sql="INSERT INTO flight_info (flight_no,city_from,city_to,"
                  "time_begin,time_end,"
                  "company,plane_size,ticket,vip_ticket,cancel_price,price,vip_price,"
                  "airport_from,airport_to,"
                  "isTrans,city_trans,trans_begin,trans_end,airport_trans) "
                  "VALUES (?,?,?,?,?,?,?,?,?,"
                  "?,?,?,?,?,?,?,?,?,?)";
    QSqlQuery query(personaldb);
    query.prepare(sql);
    query.addBindValue(flight_no);
    query.addBindValue(city_from);
    query.addBindValue(city_to);
    query.addBindValue(begin.toString("yyyy-MM-dd HH:mm:ss"));
    query.addBindValue(end.toString("yyyy-MM-dd HH:mm:ss"));
    query.addBindValue(company);
    query.addBindValue(plane_size);
    if(plane_size=="大"){
        query.addBindValue(200);
        query.addBindValue(50);
        vip+=120;
        common+=120;
    }else{
        query.addBindValue(150);
        query.addBindValue(30);
        vip+=70;
        common+=70;
    }
    query.addBindValue(common*0.1);
    query.addBindValue(common);
    query.addBindValue(vip);
    query.addBindValue(airport_from);
    query.addBindValue(airport_to);
    if(istrans){
        query.addBindValue("是");
        query.addBindValue(city_trans);
        query.addBindValue(trans1.toString("yyyy-MM-dd HH:mm:ss"));
        query.addBindValue(trans2.toString("yyyy-MM-dd HH:mm:ss"));
        query.addBindValue(airport_trans);
    }else{
        query.addBindValue("否");
        query.addBindValue(QVariant());
        query.addBindValue(QVariant());
        query.addBindValue(QVariant());
        query.addBindValue(QVariant());
    }
    if(query.exec()){
        CustomMessageBox("提示","航班添加成功！").exec();
    } else {
        CustomMessageBox("警告","航班添加失败！").exec();
    }
    return;

}

//查询信息
void StfmodiWidget::search(const QString flight_id,const QString city_from,const QString city_to,const QDate time_go,int index){
    //查询
    QSqlQuery q(personaldb);
    QString sql;
    if(flight_id.isEmpty()){
        sql="SELECT flight_no,city_from,city_to,time_begin,time_end,price,vip_price,city_trans,trans_begin,trans_end,airport_from,airport_to,airport_trans,plane_size,company "
                      " FROM flight_info WHERE city_from=? AND city_to=? AND time_begin>=? AND time_begin<=? ";
    }else{
        sql="SELECT flight_no,city_from,city_to,time_begin,time_end,price,vip_price,city_trans,trans_begin,trans_end,airport_from,airport_to,airport_trans,plane_size,company "
              " FROM flight_info WHERE flight_no=?  ";
    }
    sql+=" ORDER BY time_begin LIMIT 200";
    //查询时间判断
    QDateTime start=QDateTime(time_go, QTime(0, 0, 0));
    QDateTime end=start.addDays(1);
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
        CustomMessageBox("警告","查询错误").exec();
        return ;
    }
    //显示
    int row=0;
    while(q.next()){
        if(index==1){
            ui->Flighttable_2->insertRow(row);
        }else{
            ui->Flighttable_3->insertRow(row);
        }
        QString flight_no=q.value("flight_no").toString(); //航班号
        //出发时间
        QString time_begin_raw = q.value("time_begin").toString();
        QDateTime time_begin_dt = QDateTime::fromString(time_begin_raw, Qt::ISODate);
        QString time_begin = time_begin_dt.toString("yyyy-MM-dd HH:mm");

        //中转到达时间
        QString trans_begin_raw = q.value("trans_begin").toString();
        QDateTime trans_begin_dt = QDateTime::fromString(trans_begin_raw, Qt::ISODate);
        QString trans_begin = trans_begin_dt.toString("yyyy-MM-dd HH:mm");

        //中转出发时间
        QString trans_end_raw = q.value("trans_end").toString();
        QDateTime trans_end_dt = QDateTime::fromString(trans_end_raw, Qt::ISODate);
        QString trans_end = trans_end_dt.toString("yyyy-MM-dd HH:mm");

        //到达时间
        QString time_end_raw= q.value("time_end").toString();
        QDateTime time_end_dt = QDateTime::fromString(time_end_raw, Qt::ISODate);
        QString time_end= time_end_dt.toString("yyyy-MM-dd HH:mm");

        QString city_from=q.value("city_from").toString();//出发城市
        QString city_trans=q.value("city_trans").toString();//中转城市
        QString city_to=q.value("city_to").toString();//到达城市
        QString airport_from=q.value("airport_from").toString();//出发机场
         QString airport_trans=q.value("airport_trans").toString();//中转机场
        QString airport_to=q.value("airport_to").toString();//到达机场
        QString vip_price=q.value("vip_price").toString();//商务票价
        QString price=q.value("price").toString();//经济票价
        QString plane_size=q.value("plane_size").toString();//飞机类型
        QString company=q.value("company").toString();//航空公司
        QList<QString> rowData = {flight_no,time_begin,trans_begin,trans_end,time_end,city_from,city_trans,city_to,airport_from,airport_trans,airport_to,vip_price,price,plane_size,company};
        for (int c = 0; c < rowData.size(); c++) {
            QTableWidgetItem* item = new QTableWidgetItem(rowData[c]);
            if(index==1){
                ui->Flighttable_2->setItem(row,c, item);
            }else{
                if(c == 0){
                    item->setFlags(item->flags() & ~Qt::ItemIsEditable); //航班号不可编辑
                }
                ui->Flighttable_3->setItem(row,c, item);
            }
        }
        row++;
    }
    if(row==0){
        CustomMessageBox("警告","未查询到航班！").exec();
    }
    return ;
}

//删除航班
void StfmodiWidget::on_Btn_delete_2_clicked()
{
    QTableWidget* table=ui->Flighttable_2;
    QList<QTableWidgetItem*> selected=table->selectedItems();
    if(selected.isEmpty()){
        CustomMessageBox("警告","请先选中目标行的任一单元格！").exec();
        return;
    }
    int row = selected.first()->row();
    QString flight_no=table->item(row, 0)->text().trimmed();//主键

    if(flight_no.isEmpty()){
        CustomMessageBox("警告","航班号为空，无法删除！").exec();
        return;
    }

    //用户确认
    if (CustomMessageBox("确认删除","确定要删除该航班吗",true).exec()!=QDialog::Accepted) {
        return;
    }

    //执行SQL
    QSqlQuery query(personaldb);
    // 先删除订单
    query.prepare("DELETE FROM order_info WHERE flight_num = ?");
    query.addBindValue(flight_no);
    if(!query.exec()){
        CustomMessageBox("警告", "删除订单失败！").exec();
        return;
    }
    query.prepare("DELETE FROM flight_info WHERE flight_no = ?");
    query.addBindValue(flight_no);
    if(query.exec()){
        CustomMessageBox("提示","删除成功！").exec();
        table->removeRow(row);
    } else {
        CustomMessageBox("警告","删除失败！").exec();
    }
}


void StfmodiWidget::on_Btn_search_5_clicked()
{
    //当前索引
    int index=ui->stackedWidget->currentIndex();

    QString flight_no=ui->Btn_search_1->text().trimmed();
    QString city_from=ui->Btn_search_2->text().trimmed();
    QString city_to=ui->Btn_search_4->text().trimmed();
    QDate time_go=ui->Btn_search_3->date();
    if(flight_no.isEmpty()&&(city_from.isEmpty()||city_to.isEmpty())){
        CustomMessageBox("警告","航班号或者起始地点不能为空！").exec();
        return ;
    }
    //查询
    //清空
    if(index==1){
        ui->Flighttable_2->clearContents();
        ui->Flighttable_2->setRowCount(0);
    }else{
        ui->Flighttable_3->clearContents();
        ui->Flighttable_3->setRowCount(0);
    }

    search(flight_no,city_from,city_to,time_go,index);
}

//修改信息
void StfmodiWidget::on_Btn_delay_2_clicked()
{
    QTableWidget* table=ui->Flighttable_3;
    QList<QTableWidgetItem*> selected=table->selectedItems();
    if (selected.isEmpty()) {
        CustomMessageBox("警告","请先选中目标行的任一单元格！").exec();
        return;
    }

    //获取数据
    auto safeItem = [&](int r, int c) {
        QTableWidgetItem *it = table->item(r, c);
        return it ? it->text() : "";
    };

    int row=selected.first()->row(); // 获取选中行的行号
    QString flight_no=safeItem(row, 0).trimmed(); //航班号
    QString time_begin=safeItem(row, 1);//出发时间
    QString time_end=safeItem(row, 4);//到达时间
    QString city_from=safeItem(row, 5).trimmed();//出发城市
    QString city_to=safeItem(row, 7).trimmed();//到达城市
    QString airport_from=safeItem(row, 8).trimmed();//出发机场
    QString airport_to=safeItem(row, 10).trimmed();//到达机场
    QString vip_price=safeItem(row,11).trimmed();//商务票价
    QString price=safeItem(row, 12).trimmed();//经济票价
    QString plane_size=safeItem(row, 13).trimmed();//飞机类型
    QString company=safeItem(row, 14).trimmed();//航空公司
    //判断是否中转
    QString trans_begin=safeItem(row, 2);//中转到达时间
    QString trans_end=safeItem(row, 3);//中转出发时间
    QString city_trans=safeItem(row, 6).trimmed();//中转城市
    QString airport_trans=safeItem(row, 9).trimmed();//中转机场
    //判断数据是否为空
    if(flight_no.isEmpty()){
        CustomMessageBox("警告","航班号不可修改为空！").exec();
        return;
    }
    if(time_begin.isEmpty()||time_end.isEmpty()){
        CustomMessageBox("警告","出发/到达时间不可修改为空！").exec();
        return;
    }
    if(city_from.isEmpty()||city_to.isEmpty()||airport_from.isEmpty()||airport_to.isEmpty()){
        CustomMessageBox("警告","出发/到达的城市/机场不可修改为空！").exec();
        return;
    }
    if(vip_price.isEmpty()||price.isEmpty()){
        CustomMessageBox("警告","各舱位的价格不可修改为空！").exec();
        return;
    }
    if(plane_size.isEmpty()){
        CustomMessageBox("警告","飞机的型号不可修改为空！").exec();
        return;
    }
    if(company.isEmpty()){
        CustomMessageBox("警告","航空公司不可修改为空！").exec();
        return;
    }
    //中转
    bool istrans;
    if(trans_begin.isEmpty()&&trans_end.isEmpty()&&city_trans.isEmpty()&&airport_trans.isEmpty()){
        istrans=false;
    }else{
        istrans=true;
    }
    if(istrans&&(trans_begin.isEmpty()||trans_end.isEmpty()||city_trans.isEmpty()||airport_trans.isEmpty())){
        CustomMessageBox("警告","请修改完整的中转信息！").exec();
        return;
    }
    //判断输入是否合理
    bool isvalid;
    QDateTime begin = QDateTime::fromString(time_begin, "yyyy-MM-dd HH:mm");
    QDateTime end=QDateTime::fromString(time_end,"yyyy-MM-dd HH:mm");
    isvalid=begin.isValid()&&end.isValid();
    QDateTime trans1;
    QDateTime trans2;
    if(istrans){
        trans1=QDateTime::fromString(trans_begin,"yyyy-MM-dd HH:mm");
        trans2=QDateTime::fromString(trans_end,"yyyy-MM-dd HH:mm");
        isvalid=isvalid&&trans1.isValid()&&trans2.isValid();
    }
    if (isvalid) {
        qDebug()<<"时间有效"<<begin;
    } else {
        CustomMessageBox("警告","请按2025-01-01 14:30格式输入时间！").exec();
        qDebug()<<"时间无效";
        return;
    }
    if(begin<QDateTime::currentDateTime()){
        CustomMessageBox("警告","出发时间不得早于当前时间！").exec();
        return;
    }
    if(begin>end){
        CustomMessageBox("警告","到达时间不得早于出发时间！").exec();
        return;
    }
    if(istrans){
        if(trans1>trans2){
            CustomMessageBox("警告","中转出发时间不得早于中转到达时间！").exec();
            return;
        }
        if(trans1<begin){
            CustomMessageBox("警告","中转到达时间不得早于出发时间！").exec();
            return;
        }
        if(trans2>end){
            CustomMessageBox("警告","到达时间不得早于中转出发时间！").exec();
            return;
        }
    }
    int vip=vip_price.toInt();
    int common=price.toInt();
    if(vip<=0||common<=0||vip<=common){
        CustomMessageBox("警告","请修改合理的票价！").exec();
        return;
    }
    if(plane_size!="大"&&plane_size!="中"){
        CustomMessageBox("警告","飞机型号只能为大或者中！").exec();
        return;
    }

    //存入数据库
    if(!db.isConnected()){
        qDebug()<<"请检查连接！";
        return;
    }
    QSqlQuery q(personaldb);
    q.prepare("UPDATE flight_info SET city_from=?"
              ",city_to=?,time_begin=?,time_end=?,price=?"
              ",vip_price=?,city_trans=?,trans_begin=?"
              ",trans_end=?,airport_from=?,airport_to=?"
              ",airport_trans=?,plane_size=?,company=? WHERE flight_no=?");
    q.addBindValue(city_from);
    q.addBindValue(city_to);
    q.addBindValue(begin.toString("yyyy-MM-dd HH:mm:ss"));
    q.addBindValue(end.toString("yyyy-MM-dd HH:mm:ss"));
    q.addBindValue(common);
    q.addBindValue(vip);
    q.addBindValue(city_trans);
    q.addBindValue(trans1.toString("yyyy-MM-dd HH:mm:ss"));
    q.addBindValue(trans2.toString("yyyy-MM-dd HH:mm:ss"));
    q.addBindValue(airport_from);
    q.addBindValue(airport_to);
    q.addBindValue(airport_trans);
    q.addBindValue(plane_size);
    q.addBindValue(company);
    q.addBindValue(flight_no);

    if (!q.exec()) {
        CustomMessageBox("警告","修改失败！").exec();
        return;
    }

    CustomMessageBox("提示","修改成功！").exec();
}

