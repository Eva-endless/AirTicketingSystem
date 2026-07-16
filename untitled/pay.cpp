#include "pay.h"
#include "ui_pay.h"
#include <QSqlQueryModel>
#include <QDebug>
#include "pagestatemanager.h"
#include "custommessagebox.h"
#include"login.h"

PayWidget::PayWidget(sqlconnection& dbo, QString go_no, QString back_no, bool isChangeTicket, QString originalOrderNo, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::PayWidget)
    , db(dbo)
    , go_no(go_no)
    , back_no(back_no)
    , isChangeTicket(isChangeTicket)
    , originalOrderNo(originalOrderNo)
{
    ui->setupUi(this);
    PageStateManager::getInstance()->registerPage(this);
    personaldb = db.getDB();
    QString business;
    if(back_no == ""){
        isBack = false;
    }else{
        isBack = true;
    }

    select_model = new QSqlQueryModel(this);
    ui->select_tb->setModel(select_model);

    ui->select_tb->horizontalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    ui->select_tb->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    ui->select_tb->setAttribute(Qt::WA_TranslucentBackground, true);
    ui->select_tb->setColumnWidth(0, 200);
    ui->select_tb->setColumnWidth(1, 700);
    ui->select_tb->setRowHeight(0, 40);
    ui->select_tb->setShowGrid(false);
    ui->select_tb->verticalHeader()->hide();

    ui->select_tb->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->select_tb->setSelectionMode(QAbstractItemView::SingleSelection);

    ui->select_tb->setStyleSheet(R"(

        QTableView {
            background-color: transparent;
            color: white;
            font-family: "Microsoft YaHei UI";
            font-size: 22px;
            font-weight: bold;
            outline: none;
        }

        QTableView::item {
            background-color: transparent;
            border: none;
            outline: none;
            text-align: center;
        }

        /*选中*/
        QTableView::item:selected {
            background-color: #E6E6FA;
            color: #6A6480;
            border: none;
            outline: none;
            border-style: none;
        }

        /*水平表头*/
        QHeaderView::section:horizontal {
            background-color: transparent;
            color: white;
            padding: 6px;
            font-family: "Microsoft YaHei UI";
            font-size: 22px;
            font-weight: bold !important;
            border: none;
            outline: none;
        }

        /* 垂直表头：隐藏 */
        QHeaderView::section:vertical {
            display: none;
            background-color: transparent;
        }

        /* 表头整体：无边框*/
        QHeaderView {
            background-color: transparent;
            border: none;
            outline: none;
        }

        /*禁用所有聚焦相关边框*/
        QTableView:focus,
        QHeaderView:focus,
        QTableView::item:focus {
            outline: none;
            border: none;
        }
    )");

    if (isChangeTicket && !originalOrderNo.isEmpty() && db.isConnected()) {
        QString sql = "select fpassenger_name, fpassenger_id from order_info where order_num=? and iscancel=0";

        QSqlQuery query(personaldb);
        query.prepare(sql);
        query.addBindValue(originalOrderNo);

        if (query.exec() && query.next()) {
            originalPassengerName = query.value(0).toString().trimmed();
            originalPassengerId = query.value(1).toString().trimmed();
            qDebug() << "原订单乘机人：" << originalPassengerName << "，身份证：" << originalPassengerId;

            QString checkSql = "SELECT COUNT(*) from selected_passenger where passenger_num=? and id=?";
            QSqlQuery checkQuery(personaldb);
            checkQuery.prepare(checkSql);
            checkQuery.addBindValue(LoginWidget::getNum());
            checkQuery.addBindValue(originalPassengerId);
            if (checkQuery.exec() && checkQuery.next() && checkQuery.value(0).toInt() == 0) {
                QString insertSql = "insert into selected_passenger (passenger_num, name, id) values(?,?,?)";
                QSqlQuery insertQuery(personaldb);
                insertQuery.prepare(insertSql);
                insertQuery.addBindValue(LoginWidget::getNum());
                insertQuery.addBindValue(originalPassengerName);
                insertQuery.addBindValue(originalPassengerId);
                if (insertQuery.exec()) {
                    qDebug() << "原订单乘机人已自动添加到乘机人列表";
                } else {
                    qDebug() << "自动插入原乘机人失败：" << insertQuery.lastError().text();
                }
            }

        } else {
            qDebug() << "查询原订单乘机人失败：" << query.lastError().text();
            CustomMessageBox("错误", "无法获取原订单的乘机人信息").exec();
        }
    }

    this->hide();
}

PayWidget::~PayWidget()
{
    delete ui;
}

bool PayWidget::isidvalid(const QString& id){
    //18位
    if(id.length()!=18){
        return false;
    }
    //前17位是数字
    for(int i=0;i<17;i++){
        if(!id.at(i).isDigit()){
            return false;
        }
    }
    QChar lastnumber=id.at(17).toUpper().toLatin1();
    if(!(lastnumber.isDigit()||lastnumber=='X')){
        return false;
    }
    //校验出生日期
    int year=id.mid(6,4).toInt();
    int month=id.mid(10,2).toInt();
    int day=id.mid(12,2).toInt();
    QDate birth(year,month,day);
    if(!birth.isValid()){
        return false;
    }
    //校验位是否出错
    const int weight[] = {7, 9, 10, 5, 8, 4, 2, 1, 6, 3, 7, 9, 10, 5, 8, 4, 2};
    const char check[] = {'1', '0', 'X', '9', '8', '7', '6', '5', '4', '3', '2'};
    int sum=0;
    for(int i=0;i<17;i++){
        sum=sum+id.at(i).digitValue()*weight[i];
    }
    int remain_num=sum%11;
    if(lastnumber!=check[remain_num]){
        return false;
    }
    return true;
}

void PayWidget::on_Btn_back_clicked()
{
    emit signalBackToShow();
    this->hide();
    qDebug()<<"back";
    qDebug()<<"*****";
}

void PayWidget::on_Btn_select_clicked()
{
    ui->stackedWidget->setCurrentIndex(0);
    selectedName = "";
    selectedId = "";

    if (!db.isConnected()) {
        qDebug() << "请检查连接！";
        return;
    }

    QString passenger_num = LoginWidget::getNum();
    qDebug() << "当前用户Num：" << passenger_num;

    if (passenger_num.isEmpty()) {
        CustomMessageBox("错误", "未获取用户账号！").exec();
        return;
    }

    QString sql = "select name, id from `selected_passenger` where passenger_num = ?";
    QSqlQuery query(personaldb);
    query.prepare(sql);
    query.addBindValue(passenger_num);

    if (!query.exec()) {
        qDebug() << "查询失败：" << query.lastError().text();;
        CustomMessageBox("错误", "乘机人员名单查询失败！").exec();
        return;
    }

    select_model->setQuery(std::move(query));
    select_model->setHeaderData(0, Qt::Horizontal, "乘机人姓名");
    select_model->setHeaderData(1, Qt::Horizontal, "乘机人身份证号码");

    if (isChangeTicket && !originalPassengerId.isEmpty()) {
        for (int row = 0; row < select_model->rowCount(); row++) {
            QModelIndex idIndex = select_model->index(row, 1);
            QString currentId = select_model->data(idIndex).toString().trimmed();
            if (currentId == originalPassengerId) {
                ui->select_tb->selectRow(row);
                selectedName = originalPassengerName;
                selectedId = originalPassengerId;
                qDebug() << "改签自动选中乘机人：" << selectedName << selectedId;
                break;
            }
        }

        ui->select_tb->setSelectionMode(QAbstractItemView::NoSelection);  //不可切换选择
    } else {
        ui->select_tb->setSelectionMode(QAbstractItemView::SingleSelection);
    }

}


void PayWidget::on_Btn_add_clicked()
{
    if(isChangeTicket){
        qDebug() << "改签模式：不可新增乘机人";
        CustomMessageBox("错误","改签模式，不可添加乘机人！").exec();
        return;
    }
    ui->stackedWidget->setCurrentIndex(1);
    ui->name_le->setFocus();
}


void PayWidget::on_enter_btn_2_clicked()
{
    if (!db.isConnected()) {
        qDebug() << "请检查连接！";
        return;
    }

    QString name = ui->name_le->text().trimmed();
    QString id = ui->id_le->text().trimmed();
    if(name.isEmpty()){
        CustomMessageBox("错误", "请输入新乘机人员姓名").exec();
        return;
    }else if(id.isEmpty()){
        CustomMessageBox("错误", "请输入新乘机人员身份证号码").exec();
        return;
    }

    if(!isidvalid(id)){
        CustomMessageBox("错误", "请输入合法的身份证号").exec();
        ui->id_le->clear();
        return ;
    }

    QString passenger_num = LoginWidget::getNum();
    qDebug() << "当前用户Num：" << passenger_num;

    if (passenger_num.isEmpty()) {
        CustomMessageBox("错误", "未获取到用户账号！").exec();
        return;
    }

    QSqlQuery checkQuery(personaldb);
    QString checkSql = "select * from selected_passenger where passenger_num=? and id=?";
    checkQuery.prepare(checkSql);
    checkQuery.addBindValue(passenger_num);
    checkQuery.addBindValue(id);

    if (!checkQuery.exec()) {
        qDebug() << "查询乘机人失败：" << checkQuery.lastError().text();
        CustomMessageBox("错误", "查询乘机人信息失败").exec();
        return;
    }

    if (checkQuery.next()) {
        CustomMessageBox("提示", "乘机人不可重复添加！").exec();
        return;
    }

    QString sql = "insert into selected_passenger values (?,?,?)";

    QSqlQuery query(personaldb);
    query.prepare(sql);
    query.addBindValue(passenger_num);
    query.addBindValue(name);
    query.addBindValue(id);

    if (!query.exec()) {
        qDebug() << "新乘机人员加入失败：" << query.lastError().text();;
        CustomMessageBox("错误", "新乘机人员添加失败").exec();
        return;
    }
    CustomMessageBox("成功","新乘机人添加成功！").exec();

}


void PayWidget::on_pay_btn_1_clicked()
{

    if (isChangeTicket && !originalPassengerId.isEmpty()) {
        selectedName = originalPassengerName;
        selectedId = originalPassengerId;
        ui->selected_name_lb->setText("乘机人："+selectedName);
        ui->selected_id_lb->setText("身份证号码："+selectedId);
    } else {
        QItemSelectionModel *selectionModel = ui->select_tb->selectionModel();
        if (!selectionModel) {
            qDebug() << "错误：selectionModel 为空！";
            CustomMessageBox("错误", "表格选择功能异常！").exec();
            return;
        }
        QModelIndexList selectedRow = ui->select_tb->selectionModel()->selectedRows();
        if (selectedRow.isEmpty()) {
            CustomMessageBox("错误", "请选择一位乘机人员！").exec();
            qDebug() << "未选择一位乘机人员";
            return;
        }
        QModelIndex selectedIndex = selectedRow.first();
        selectedName = select_model->data(select_model->index(selectedIndex.row(), 0)).toString();
        selectedId = select_model->data(select_model->index(selectedIndex.row(), 1)).toString();
    }

    ui->stackedWidget->setCurrentIndex(2);
    if(!isChangeTicket){
        ui->cancel_price_lb->hide();
    }

    qDebug() << "当前选择乘机人姓名：" << selectedName;
    qDebug() << "当前选择乘机人身份证号码：" << selectedId;

    ui->selected_name_lb->setText("乘机人："+selectedName);
    ui->selected_id_lb->setText("身份证号码："+selectedId);

    double economyPrice = 0.00;
    double businessPrice = 0.00;
    double economyPriceBack = 0.00;
    double businessPriceBack = 0.00;
    double TEPrice = 0.00;
    double TBPrice = 0.00;
    double cancel_price = 0.00;
    QString plane_size = "";
    QString plane_size_back = "";
    double fee = 0.00;

    QString sql = "select price, vip_price, cancel_price, plane_size from flight_info where flight_no=?";
    QSqlQuery query(personaldb);
    query.prepare(sql);
    query.addBindValue(go_no);

    if (!query.exec() || !query.next()) {
        qDebug() << "查询去程价格失败：" << query.lastError().text();
        economyPrice = 0.00;
        businessPrice = 0.00;
    } else {
        economyPrice = query.value(0).toDouble();
        businessPrice = query.value(1).toDouble();
        cancel_price_go = query.value(2).toDouble();
        plane_size = query.value(3).toString();
    }
    TEPrice += economyPrice;
    TBPrice += businessPrice;
    cancel_price += cancel_price_go;
    

    if(isBack){
        QString sqlBack = "select price, vip_price, cancel_price, plane_size from flight_info where flight_no=?";
        QSqlQuery queryBack(personaldb);
        queryBack.prepare(sqlBack);
        queryBack.addBindValue(back_no);

        if (!queryBack.exec() || !queryBack.next()) {
            qDebug() << "查询返程价格失败：" << queryBack.lastError().text();
            economyPriceBack = 0.00;
            businessPriceBack = 0.00;
        } else {
            economyPriceBack = queryBack.value(0).toDouble();
            businessPriceBack = queryBack.value(1).toDouble();
            cancel_price_back = queryBack.value(2).toDouble();
            plane_size_back = queryBack.value(3).toString();
        }
        TEPrice += economyPriceBack;
        TBPrice += businessPriceBack;
        cancel_price += cancel_price_back;
    }
    if(plane_size == "大" && plane_size_back == ""){
        fee = 120.00;
    }else if(plane_size == "中" && plane_size_back == ""){
        fee = 70.00;
    }else if(plane_size == "大" && plane_size_back == "大"){
        fee = 240.00;
    }else if(plane_size == "中" && plane_size_back == "中"){
        fee = 140.00;
    }else if((plane_size == "中" && plane_size_back == "大") || (plane_size == "大" && plane_size_back == "中")){
        fee = 190.00;
    }

    ui->seat_rb->setText("经济舱:￥"+QString::number(TEPrice, 'f', 2)+"（含机建燃油费￥"+QString::number(fee)+"）");
    ui->vip_seat_rb->setText("商务舱:￥"+QString::number(TBPrice, 'f', 2)+"（含机建燃油费￥"+QString::number(fee)+"）");
    if(!isChangeTicket){
        ui->cancel_price_lb->hide();
    }else{
        ui->cancel_price_lb->setText("改签费用：￥"+QString::number(cancel_price, 'f', 2));
    }

}

bool PayWidget::isDuplicateTicket(const QString& flightNo, const QString& passengerId)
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
        qDebug() << "重复购票校验失败：" << query.lastError().text();
        CustomMessageBox("警告", "校验订单状态失败，请重试！").exec();
        return true; //避免重复创建
    }

    //若查询结果大于0:重复购票
    return query.value(0).toInt() > 0;
}
void PayWidget::on_pay_btn_3_clicked()
{
    QString passenger_num = LoginWidget::getNum();
    qDebug() << "当前用户Num：" << passenger_num;

    if(ui->seat_rb->isChecked()){
        selectedSeatType = "经济舱";
    }else if(ui->vip_seat_rb->isChecked()){
        selectedSeatType = "商务舱";
    }else{
        CustomMessageBox("提示", "请选择座位类型（经济舱/商务舱）！").exec();
        return;
    }

    qDebug() << "选中的座位类型：" << selectedSeatType;

    //开启事务
    if (!personaldb.transaction()) {
        CustomMessageBox("错误", "系统繁忙，无法创建订单！").exec();
        return;
    }

    double goPrice = 0.00;
    double backPrice = 0.00;
    bool allSuccess = false;

    QString flightSql;
    if(selectedSeatType == "经济舱"){
        flightSql = "select price, cancel_price from flight_info where flight_no = ?";
    }else{
        flightSql = "select vip_price, cancel_price from flight_info where flight_no = ?";
    }

    QSqlQuery flightQuery(personaldb);
    flightQuery.prepare(flightSql);
    flightQuery.addBindValue(go_no);

    if (!flightQuery.exec() || !flightQuery.next()) {
        qDebug() << "无法查询座位价格" << flightQuery.lastError().text();
        personaldb.rollback();
        return;
    }

    goPrice = flightQuery.value(0).toDouble();
    cancel_price_go = flightQuery.value(1).toDouble();

    if (isDuplicateTicket(go_no, selectedId)) {
        CustomMessageBox("付款失败", "重复购票！不可付款").exec();
        personaldb.rollback();
        return;
    }

    if (isChangeTicket) {
        QString originalSql = "SELECT flight_num, seat_type FROM order_info WHERE order_num = ?";
        QSqlQuery originalQuery(personaldb);
        originalQuery.prepare(originalSql);
        originalQuery.addBindValue(originalOrderNo);

        if (originalQuery.exec() && originalQuery.next()) {
            QString originalFlightNo = originalQuery.value(0).toString();
            QString originalSeatType = originalQuery.value(1).toString();

            //原航班票数+1
            if (!updateFlightTicketCount(originalFlightNo, originalSeatType, 1)) {
                CustomMessageBox("错误", "原航班票数恢复失败！").exec();
                personaldb.rollback();
                return;
            }
            qDebug() << "改签：原航班" << originalFlightNo << "票数+1";

            QString cancelOldOrderSql = "UPDATE order_info SET iscancel=1 WHERE order_num=?";
            QSqlQuery cancelQuery(personaldb);
            cancelQuery.prepare(cancelOldOrderSql);
            cancelQuery.addBindValue(originalOrderNo);
            if (!cancelQuery.exec()) {
                updateFlightTicketCount(originalFlightNo, originalSeatType, -1);
                personaldb.rollback();
                CustomMessageBox("改签失败", "原订单取消失败").exec();
                return;
            }
        } else {
            qDebug() << "查询原订单信息失败：" << originalQuery.lastError().text();
            personaldb.rollback();
            return;
        }
    }

    QString isblack_sql="SELECT isblack FROM passenger_info WHERE passenger_num=? ";
    QSqlQuery isblack_query(personaldb);
    isblack_query.prepare(isblack_sql);
    isblack_query.addBindValue(passenger_num);
    if(!isblack_query.exec()){
        qDebug() << "查询账户信息失败" << isblack_query.lastError().text();
        CustomMessageBox("警告", "查询账户信息失败！").exec();
        return ;
    }
    isblack_query.next();
    int isblack=isblack_query.value(0).toInt();
    if(isblack==1){
        CustomMessageBox("支付失败", "您的账号已被冻结，无法购票！").exec();
        return;
    }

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
                    ) values(?,?,?,0,?,?,1,0,?,?,?,?)
    )";
    QSqlQuery InsertQuery(personaldb);
    InsertQuery.prepare(insertSql);
    InsertQuery.addBindValue(passenger_num);
    InsertQuery.addBindValue(go_no);
    InsertQuery.addBindValue(goPrice);
    InsertQuery.addBindValue(selectedSeatType);
    InsertQuery.addBindValue("未选");
    InsertQuery.addBindValue(selectedName);
    InsertQuery.addBindValue(selectedId);
    InsertQuery.addBindValue(isChangeTicket?1:0);
    InsertQuery.addBindValue(cancel_price_go);

    if (!InsertQuery.exec()) {
        qDebug() << (isChangeTicket?"改签":"购票") << "订单创建失败" << InsertQuery.lastError().text();
        personaldb.rollback();
        CustomMessageBox("错误", isChangeTicket?"改签订单创建失败！":"订单创建失败！");
        return;
    }

    //去程票数-1
    if (!updateFlightTicketCount(go_no, selectedSeatType, -1)) {
        CustomMessageBox("错误", "去程航班票数更新失败，可能票数不足！").exec();
        personaldb.rollback(); //统一回滚
        return;
    }
    qDebug() << "订票：去程航班" << go_no << "票数-1";

    //返程票数更新
    if(isBack){
        // 修复返程查询逻辑：需查询 cancel_price
        if(selectedSeatType == "经济舱"){
            flightSql = "select price, cancel_price from flight_info where flight_no = ?";
        }else{
            flightSql = "select vip_price, cancel_price from flight_info where flight_no = ?";
        }

        QSqlQuery flightQueryBack(personaldb);
        flightQueryBack.prepare(flightSql);
        flightQueryBack.addBindValue(back_no);

        if(!flightQueryBack.exec() || !flightQueryBack.next()) {
            qDebug() << "无法查询座位价格" << flightQueryBack.lastError().text();
            CustomMessageBox("错误", "查询返程航班价格失败！").exec();
            personaldb.rollback();
            return;
        }

        backPrice = flightQueryBack.value(0).toDouble();
        cancel_price_back = flightQueryBack.value(1).toDouble();

        if(isDuplicateTicket(back_no, selectedId)) {
            CustomMessageBox("付款失败", "重复购票！不可付款").exec();
            personaldb.rollback();
            return;
        }

        QSqlQuery InsertQueryBack(personaldb);
        InsertQueryBack.prepare(insertSql);
        InsertQueryBack.addBindValue(passenger_num);
        InsertQueryBack.addBindValue(back_no);
        InsertQueryBack.addBindValue(backPrice);
        InsertQueryBack.addBindValue(selectedSeatType);
        InsertQueryBack.addBindValue("未选");
        InsertQueryBack.addBindValue(selectedName);
        InsertQueryBack.addBindValue(selectedId);
        InsertQueryBack.addBindValue(isChangeTicket?1:0);
        InsertQueryBack.addBindValue(cancel_price_back);

        if(!InsertQueryBack.exec()) {
            qDebug() << (isChangeTicket?"返程改签":"返程购票") << "订单创建失败" << InsertQueryBack.lastError().text();
            CustomMessageBox("错误", isChangeTicket?"返程改签订单创建失败！":"返程订单创建失败！");
            personaldb.rollback();
            return;
        }

        //返程航班票数-1
        if(!updateFlightTicketCount(back_no, selectedSeatType, -1)) {
            CustomMessageBox("错误", "返程航班票数更新失败，可能票数不足！").exec();
            personaldb.rollback();
            return;
        }
        qDebug() << "订票：返程航班" << back_no << "票数-1";
    }

    allSuccess = personaldb.commit();
    if (allSuccess) {
        CustomMessageBox(isChangeTicket?"改签成功！":"付款成功",
                         isChangeTicket?"正在跳转支付...改签支付成功！即将回到主页面":"正在跳转支付...支付成功！即将回到主页面").exec();
        HomeWidget* hw=new HomeWidget(nullptr,db);
        this->close();
        hw->show();
    } else {
        personaldb.rollback();
        CustomMessageBox("错误", "订单提交失败，请重试！").exec();
    }
}


void PayWidget::on_favourite_btn_1_clicked()
{
    QItemSelectionModel *selectionModel = ui->select_tb->selectionModel();
    if (!selectionModel) {
        qDebug() << "错误：selectionModel 为空！";
        CustomMessageBox("错误", "表格选择功能异常！").exec();
        return;
    }
    QModelIndexList selectedRow = ui->select_tb->selectionModel()->selectedRows();
    if (selectedRow.isEmpty() || selectedSeatType=="") {
        CustomMessageBox("错误", "请选择一位乘机人员且选择座位类型！").exec();
        qDebug() << "未选择一位乘机人员且选择座位类型";
        return;
    }

}

bool PayWidget::isDuplicateFavourite(const QString& passengerNum, const QString& flightNo, const QString& passengerId) {
    if (!db.isConnected()) return true;

    QString sql = R"(
        SELECT COUNT(*) FROM favourite_order
        WHERE passenger_num = ?
          AND flight_num = ?
          AND fpassenger_id = ?
    )";

    QSqlQuery query(personaldb);
    query.prepare(sql);
    query.addBindValue(passengerNum);
    query.addBindValue(flightNo);
    query.addBindValue(passengerId);

    if (!query.exec() || !query.next()) {
        qDebug() << "重复收藏校验失败：" << query.lastError().text();
        return true;
    }

    return query.value(0).toInt() > 0;
}

void PayWidget::on_enter_btn_3_clicked()
{

    if(isChangeTicket){
        CustomMessageBox("错误","正在改签！不可收藏").exec();
    } else{
        qDebug() << "普通购票场景：执行收藏逻辑";
    }

    QString passenger_num = LoginWidget::getNum();
    qDebug() << "当前用户Num：" << passenger_num;

    if (selectedName.isEmpty() || selectedId.isEmpty()) {
        CustomMessageBox("警告", "请先选择一位乘机人员！").exec();
        return;
    }

    if(ui->seat_rb->isChecked()){
        selectedSeatType = "经济舱";
    }else if(ui->vip_seat_rb->isChecked()){
        selectedSeatType = "商务舱";
    }

    if (selectedSeatType.isEmpty()) {
        CustomMessageBox("警告", "请先选择座位类型（经济舱/商务舱）！").exec();
        return;
    }

    //收藏代码
    double goPrice = 0.00;
    double backPrice = 0.00;

    QString flightSql;
    if(selectedSeatType == "经济舱"){
        flightSql = "select price, city_from, city_to from flight_info where flight_no = ?";
    }else{
        flightSql = "select vip_price, city_from, city_to from flight_info where flight_no = ?";
    }

    QSqlQuery flightQuery(personaldb);
    flightQuery.prepare(flightSql);
    flightQuery.addBindValue(go_no);

    if (!flightQuery.exec() || !flightQuery.next()) {
        qDebug() << "收藏：无法查询航班信息" << flightQuery.lastError().text();;
        return;
    }

    goPrice = flightQuery.value(0).toDouble();
    QString city_from = flightQuery.value(1).toString();
    QString city_to = flightQuery.value(2).toString();

    if (isDuplicateFavourite(passenger_num, go_no, selectedId)) {
        CustomMessageBox("提示", "该航班已收藏，无需重复操作！").exec();
        return;
    }

    QString insertSql = R"(
                    insert into favourite_order(
                        passenger_num,
                        flight_num,
                        price,
                        isfinished,
                        seat_type,
                        fpassenger_name,
                        fpassenger_id,
                        city_from,
                        city_to
                    ) values(?,?,?,0,?,?,?,?,?)
    )";
    QSqlQuery InsertQuery(personaldb);
    InsertQuery.prepare(insertSql);
    InsertQuery.addBindValue(passenger_num);
    InsertQuery.addBindValue(go_no);
    InsertQuery.addBindValue(goPrice);
    InsertQuery.addBindValue(selectedSeatType);
    InsertQuery.addBindValue(selectedName);
    InsertQuery.addBindValue(selectedId);
    InsertQuery.addBindValue(city_from);
    InsertQuery.addBindValue(city_to);

    if (!InsertQuery.exec()) {
        CustomMessageBox("错误", "收藏失败！");
        return;
    }

    if(isBack){
        if(selectedSeatType == "经济舱"){
           flightSql = "select price from flight_info where flight_no = ?";
        }else{
            flightSql = "select vip_price from flight_info where flight_no = ?";
        }

        QSqlQuery flightQueryBack(personaldb);
        flightQueryBack.prepare(flightSql);
        flightQueryBack.addBindValue(back_no);

        if (!flightQueryBack.exec() || !flightQueryBack.next()) {
            qDebug() << "无法查询座位价格" << flightQueryBack.lastError().text();
            CustomMessageBox("错误", "查询返程航班价格失败！").exec();
            return;
        }

        backPrice = flightQueryBack.value(0).toDouble();

        if (isDuplicateFavourite(passenger_num, back_no, selectedId)) {
            CustomMessageBox("提示", "该航班已收藏，无需重复操作！").exec();
        }

        QSqlQuery InsertQueryBack(personaldb);
        InsertQueryBack.prepare(insertSql);
        InsertQueryBack.addBindValue(passenger_num);
        InsertQueryBack.addBindValue(back_no);
        InsertQueryBack.addBindValue(backPrice);
        InsertQueryBack.addBindValue(selectedSeatType);
        InsertQueryBack.addBindValue(selectedName);
        InsertQueryBack.addBindValue(selectedId);
        InsertQueryBack.addBindValue(city_to);
        InsertQueryBack.addBindValue(city_from);

        if (!InsertQueryBack.exec()) {
            CustomMessageBox("错误", "收藏失败！");
            return;
        }
    }

    CustomMessageBox("成功", "收藏成功，可在订单管理查看！").exec();

}



void PayWidget::on_delete_btn_clicked()
{
    if(isChangeTicket){
        qDebug() << "错误：改签不得删除乘机人！";
        CustomMessageBox("错误", "改签不得删除乘机人！").exec();
        return;
    }
    QString delete_passenger_name;
    QString delete_passenger_id;
    QItemSelectionModel *selectionModel = ui->select_tb->selectionModel();
    if (!selectionModel) {
        qDebug() << "错误：selectionModel 为空！";
        CustomMessageBox("错误", "表格选择功能异常！").exec();
        return;
    }
    QModelIndexList selectedRow = ui->select_tb->selectionModel()->selectedRows();
    if (selectedRow.isEmpty()) {
        CustomMessageBox("错误", "请选择一位乘机人员！").exec();
        qDebug() << "未选择一位乘机人员";
        return;
    }
    QModelIndex selectedIndex = selectedRow.first();
    delete_passenger_name = select_model->data(select_model->index(selectedIndex.row(), 0)).toString();
    delete_passenger_id = select_model->data(select_model->index(selectedIndex.row(), 1)).toString();

    QString sql = "delete from selected_passenger where name=? and id=?";

    QSqlQuery query(personaldb);
    query.prepare(sql);
    query.addBindValue(delete_passenger_name);
    query.addBindValue(delete_passenger_id);
    if(!query.exec()){
        CustomMessageBox("错误","删除该乘机人失败！").exec();
        qDebug() << "无法删除乘机人";
        return;
    }

    ui->Btn_select->click();

    CustomMessageBox("成功","删除该乘机人成功！").exec();
    qDebug() << "删除乘机人为：" << delete_passenger_name;
    qDebug() << "身份证号为：" << delete_passenger_id;
}

bool PayWidget::updateFlightTicketCount(const QString& flightNo, const QString& seatType, int changeAmount)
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
        qDebug() << "查询航班当前票数失败：" << checkQuery.lastError().text();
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
        qDebug() << "更新航班票数失败：" << query.lastError().text();
        return false;
    }

    qDebug() << "成功更新航班" << flightNo << seatType << "票数，变化量：" << changeAmount;
    return true;
}
