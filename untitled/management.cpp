#include "management.h"
#include "ui_management.h"
#include "sqlconnection.h"
#include "pagestatemanager.h"
#include "show.h"
#include "login.h"
#include <QSqlQueryModel>
#include <QDebug>
#include "custommessagebox.h"
#include <QToolTip>
#include <QStyledItemDelegate>
#include<QButtonGroup>

ManagementWidget::ManagementWidget(QWidget *parent, sqlconnection& dbo, ShowWidget* showWidget)
    : QWidget(parent)
    , ui(new Ui::ManagementWidget)
    ,choiceGroup(new QButtonGroup(this))
    , db(dbo)
    , m_showWidget(showWidget)
{
    ui->setupUi(this);
    PageStateManager::getInstance()->registerPage(this);

    ui->Btn_mytour->setCheckable(true);
    ui->Btn_mytour_2->setCheckable(true);
    ui->Btn_mytour_3->setCheckable(true);
    ui->Btn_mytour_4->setCheckable(true);

    choiceGroup->addButton(ui->Btn_mytour,0);
    choiceGroup->addButton(ui->Btn_mytour_2,1);
    choiceGroup->addButton(ui->Btn_mytour_3,2);
    choiceGroup->addButton(ui->Btn_mytour_4,3);

    connect(choiceGroup, QOverload<QAbstractButton *>::of(&QButtonGroup::buttonClicked),
            this, [this](QAbstractButton *button) {
                if (button == ui->Btn_mytour) {
                    updateFormChoice(0);  // 单程
                } else if (button == ui->Btn_mytour_2) {
                    updateFormChoice(1);  // 往返
                }else if(button==ui->Btn_mytour_3){
                    updateFormChoice(2);
                }else if(button==ui->Btn_mytour_4){
                    updateFormChoice(3);
                }
            });
    updateFormChoice(4);

    personaldb = db.getDB();
    QString economy;
    connect(this, &ManagementWidget::signalChange, m_showWidget, &ShowWidget::onReceiveChange);

    setchangedate();
    ui->Btn_loginregister->hide();

    schedule_model = new QSqlQueryModel(this);
    ui->schedule_tb->setModel(schedule_model);
    ui->schedule_tb->setStyleSheet(R"(

        QTableView {
            background-color: transparent;
            color: #6A6480;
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
            color: #6A6480;
            padding: 6px;
            font-family: "Microsoft YaHei UI";
            font-size: 22px;
            font-weight: bold;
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

        /*滑动栏*/
        QScrollBar:vertical {
            width: 10px;
            background: transparent;
            margin: 0px;
        }

        QScrollBar::handle:vertical {
            background: #cccccc;
            border-radius: 5px;
            min-height: 30px;
        }

        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {
            height: 0px;
        }

        QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical {
            background: transparent;
        }
    )");
    ui->schedule_tb->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->schedule_tb->setSelectionMode(QAbstractItemView::SingleSelection);

    favourite_model = new QSqlQueryModel(this);
    ui->favourite_tb->setModel(favourite_model);
    ui->favourite_tb->setStyleSheet(R"(

        QTableView {
            background-color: transparent;
            color: #6A6480;
            font-family: "Microsoft YaHei UI";
            font-size: 14px;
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
            color: #6A6480;
            padding: 6px;
            font-family: "Microsoft YaHei UI";
            font-size: 14px;
            font-weight: bold;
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

        /*滑动栏*/
        QScrollBar:vertical {
            width: 10px;
            background: transparent;
            margin: 0px;
        }

        QScrollBar::handle:vertical {
            background: #cccccc;
            border-radius: 5px;
            min-height: 30px;
        }

        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {
            height: 0px;
        }

        QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical {
            background: transparent;
        }
    )");

    ui->favourite_tb->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->favourite_tb->setSelectionMode(QAbstractItemView::SingleSelection);

    cancel_model = new QSqlQueryModel(this);
    ui->cancel_tb->setModel(cancel_model);
    ui->cancel_tb->setStyleSheet(R"(

        QTableView {
            background-color: transparent;
            color: #6A6480;
            font-family: "Microsoft YaHei UI";
            font-size: 16px;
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
            color: #6A6480;
            padding: 6px;
            font-family: "Microsoft YaHei UI";
            font-size: 16px;
            font-weight: bold;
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

        /*滑动栏*/
        QScrollBar:vertical {
            width: 10px;
            background: transparent;
            margin: 0px;
        }

        QScrollBar::handle:vertical {
            background: #cccccc;
            border-radius: 5px;
            min-height: 30px;
        }

        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {
            height: 0px;
        }

        QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical {
            background: transparent;
        }
    )");

    ui->cancel_tb->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->cancel_tb->setSelectionMode(QAbstractItemView::SingleSelection);

    change_model = new QSqlQueryModel(this);
    ui->change_tb->setModel(change_model);
    ui->change_tb->setStyleSheet(R"(

        QTableView {
            background-color: transparent;
            color: #6A6480;
            font-family: "Microsoft YaHei UI";
            font-size: 16px;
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
            color: #6A6480;
            padding: 6px;
            font-family: "Microsoft YaHei UI";
            font-size: 16px;
            font-weight: bold;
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

        /*滑动栏*/
        QScrollBar:vertical {
            width: 10px;
            background: transparent;
            margin: 0px;
        }

        QScrollBar::handle:vertical {
            background: #cccccc;
            border-radius: 5px;
            min-height: 30px;
        }

        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {
            height: 0px;
        }

        QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical {
            background: transparent;
        }
    )");
    ui->change_tb->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->change_tb->setSelectionMode(QAbstractItemView::SingleSelection);

    ui->istrans_lb->installEventFilter(this);
    ui->istrans_lb->setMouseTracking(true);

    ui->schedule_tb->verticalHeader()->setVisible(false);
    ui->favourite_tb->verticalHeader()->setVisible(false);
    ui->cancel_tb->verticalHeader()->setVisible(false);
    ui->change_tb->verticalHeader()->setVisible(false);
}

ManagementWidget::~ManagementWidget()
{
    delete ui;
    delete schedule_model;
    delete favourite_model;
    delete cancel_model;
    delete change_model;
}

void ManagementWidget::updateFormChoice(int type)
{
    if(type==4){
        ui->Btn_mytour->setChecked(false);
        ui->Btn_mytour_2->setChecked(false);
        ui->Btn_mytour_3->setChecked(false);
        ui->Btn_mytour_4->setChecked(false);
    }
    if(type==0){
        ui->Btn_mytour->setChecked(true);
        ui->Btn_mytour_2->setChecked(false);
        ui->Btn_mytour_3->setChecked(false);
        ui->Btn_mytour_4->setChecked(false);
    }
    if(type==1){
        ui->Btn_mytour->setChecked(false);
        ui->Btn_mytour_2->setChecked(true);
        ui->Btn_mytour_3->setChecked(false);
        ui->Btn_mytour_4->setChecked(false);
    }
    if(type==2){
        ui->Btn_mytour->setChecked(false);
        ui->Btn_mytour_2->setChecked(false);
        ui->Btn_mytour_3->setChecked(true);
        ui->Btn_mytour_4->setChecked(false);
    }
    if(type==3){
        ui->Btn_mytour->setChecked(false);
        ui->Btn_mytour_2->setChecked(false);
        ui->Btn_mytour_3->setChecked(false);
        ui->Btn_mytour_4->setChecked(true);
    }
}

void ManagementWidget::on_Btn_back_clicked()
{
    emit signalBackToHome();
    this->close();
    qDebug()<<"back";
    qDebug()<<"*****";
}

void ManagementWidget::on_Btn_mytour_3_clicked()
{
    setchangedate();
    ui->Btn_loginregister->show();
    ui->Btn_loginregister->setText("确定");
    ui->stackedWidget->setCurrentIndex(2);

    QString passenger_num = LoginWidget::getNum();
    qDebug() << "当前用户Num：" << passenger_num;

    if (passenger_num.isEmpty()) {
        CustomMessageBox("错误", "未找到身份证号！").exec();
        return;
    }

    QString sql = R"(
        select
            oi.order_num,
            oi.flight_num,
            oi.fpassenger_name,
            oi.fpassenger_id,
            fi.city_from,
            fi.city_to,
            fi.cancel_price
        from order_info oi
        inner join flight_info fi
            on oi.flight_num = fi.flight_no
        where oi.passenger_num=? and oi.isfinished=0 and oi.iscancel=0 and oi.ispaid=1
    )";

    QSqlQuery query(personaldb);
    query.prepare(sql);
    query.addBindValue(passenger_num);

    if (!query.exec()) {
        qDebug() << "查询失败：" << query.lastError().text();
        CustomMessageBox("错误", "查询订单失败").exec();
        return;
    }
    if(!query.next()){
        qDebug() << "暂无订单数据" << query.lastError().text();
        CustomMessageBox("提示", "暂无订单数据").exec();
        return;
    }

    cancel_model->setQuery(query);
    cancel_model->setHeaderData(0, Qt::Horizontal, "订单编号");
    cancel_model->setHeaderData(1, Qt::Horizontal, "航班号");
    cancel_model->setHeaderData(2, Qt::Horizontal, "乘机人");
    cancel_model->setHeaderData(3, Qt::Horizontal, "身份证号码");
    cancel_model->setHeaderData(4, Qt::Horizontal, "出发地");
    cancel_model->setHeaderData(5, Qt::Horizontal, "目的地");
    cancel_model->setHeaderData(6, Qt::Horizontal, "取消费用");

    ui->cancel_tb->resizeColumnsToContents();
    if (cancel_model->rowCount() == 0) {
        CustomMessageBox("提示", "暂无可取消行程").exec();
    }

}

void ManagementWidget::setchangedate(){

    ui->label_3->setVisible(visible);
    ui->dateTimeEdit->setVisible(visible);
    ui->time->setVisible(visible);
    visible=false;
}

void ManagementWidget::on_Btn_mytour_4_clicked() //改签
{
    visible=true;
    setchangedate();
    //设置日期
    ui->dateTimeEdit->setDate(QDate::currentDate());
    ui->stackedWidget->setCurrentIndex(3);
    ui->Btn_loginregister->show();
    ui->Btn_loginregister->setText("确认");

    QString passenger_num = LoginWidget::getNum();
    if (passenger_num.isEmpty()) {
        CustomMessageBox("错误", "未获取到身份证号！").exec();
        return;
    }

    QString sql = R"(
        select
        oi.order_num,
        oi.flight_num,
        oi.fpassenger_name,
        oi.fpassenger_id,
        fi.city_from,
        fi.city_to,
        fi.cancel_price
        from order_info oi
        inner join flight_info fi on oi.flight_num = fi.flight_no
        where oi.passenger_num=? and oi.isfinished=0 and oi.iscancel=0 and oi.ispaid=1
    )";

    QSqlQuery query(personaldb);
    query.prepare(sql);
    query.addBindValue(passenger_num);
    if (!query.exec()) {
        qDebug() << "改签订单查询失败：" << query.lastError().text();
        CustomMessageBox("错误", "查询可改签订单失败").exec();
        return;
    }

    change_model->setQuery(query);
    change_model->setHeaderData(0, Qt::Horizontal, "订单编号");
    change_model->setHeaderData(1, Qt::Horizontal, "航班号");
    change_model->setHeaderData(2, Qt::Horizontal, "乘机人");
    change_model->setHeaderData(3, Qt::Horizontal, "身份证号码");
    change_model->setHeaderData(4, Qt::Horizontal, "出发地");
    change_model->setHeaderData(5, Qt::Horizontal, "目的地");
    change_model->setHeaderData(6, Qt::Horizontal, "改签费用");

    ui->change_tb->resizeColumnsToContents();
    if (change_model->rowCount() == 0) {
        CustomMessageBox("提示", "暂无可改签行程").exec();
    }
}

class YesNoDelegate : public QStyledItemDelegate {
public:
    YesNoDelegate(QObject* parent = nullptr) : QStyledItemDelegate(parent) {}
    QString displayText(const QVariant &value, const QLocale &) const override {
        return value.toInt() == 1 ? "是" : "否";
    }
};

void ManagementWidget::on_Btn_mytour_clicked()
{
    int page=ui->stackedWidget->currentIndex();
    setchangedate();
    ui->stackedWidget->setCurrentIndex(0);
    ui->Btn_loginregister->hide();

    QString passenger_num = LoginWidget::getNum();
    qDebug() << "当前用户Num：" << passenger_num;

    if (passenger_num.isEmpty()) {
        CustomMessageBox("错误", "未获取到身份证号！").exec();
        return;
    }

    QString sql = "select order_num, flight_num, fpassenger_name, ispaid, isfinished, iscancel from order_info where passenger_num=?";

    QSqlQuery query(personaldb);
    query.prepare(sql);
    query.addBindValue(passenger_num);

    if (!query.exec()) {
        qDebug() << "查询失败：" << query.lastError().text();
        CustomMessageBox("错误", "查询订单失败").exec();
        return;
    }

    schedule_model->setQuery(query);
    schedule_model->setHeaderData(0, Qt::Horizontal, "订单编号");
    schedule_model->setHeaderData(1, Qt::Horizontal, "航班号");
    schedule_model->setHeaderData(2, Qt::Horizontal, "乘机人");
    schedule_model->setHeaderData(3, Qt::Horizontal, "是否支付");
    schedule_model->setHeaderData(4, Qt::Horizontal, "是否完成");
    schedule_model->setHeaderData(5, Qt::Horizontal, "是否取消");
    ui->schedule_tb->setItemDelegateForColumn(3, new YesNoDelegate(this));
    ui->schedule_tb->setItemDelegateForColumn(4, new YesNoDelegate(this));
    ui->schedule_tb->setItemDelegateForColumn(5, new YesNoDelegate(this));

    ui->schedule_tb->resizeColumnsToContents();

    if (schedule_model->rowCount() == 0) {
        CustomMessageBox("提示", "暂无订单数据").exec();
    }
    if(page!=4&&page!=0){
        CustomMessageBox("提示", "双击可查看订单详细信息").exec();
    }
}

void ManagementWidget::on_Btn_mytour_2_clicked()
{
    setchangedate();
    ui->stackedWidget->setCurrentIndex(1);
    ui->Btn_loginregister->show();
    ui->Btn_loginregister->setText("删除");

    QString passenger_num = LoginWidget::getNum();
    qDebug() << "当前用户Num：" << passenger_num;

    if (passenger_num.isEmpty()) {
        CustomMessageBox("错误", "未获取到身份证号！").exec();
        return;
    }

    QString sql = "select flight_num, fpassenger_name, fpassenger_id, price, isfinished, city_from, city_to, seat_type from favourite_order where passenger_num=?";

    QSqlQuery query(personaldb);
    query.prepare(sql);
    query.addBindValue(passenger_num);

    if (!query.exec()) {
        qDebug() << "查询失败：" << query.lastError().text();
        CustomMessageBox("错误", "查询收藏行程失败").exec();
        return;
    }

    favourite_model->setQuery(query);
    favourite_model->setHeaderData(0, Qt::Horizontal, "航班号");
    favourite_model->setHeaderData(1, Qt::Horizontal, "乘机人");
    favourite_model->setHeaderData(2, Qt::Horizontal, "身份证号码");
    favourite_model->setHeaderData(3, Qt::Horizontal, "订单总额");
    favourite_model->setHeaderData(4, Qt::Horizontal, "航班是否结束");
    favourite_model->setHeaderData(5, Qt::Horizontal, "出发地");
    favourite_model->setHeaderData(6, Qt::Horizontal, "目的地");
    favourite_model->setHeaderData(7, Qt::Horizontal, "座位类型");

    ui->favourite_tb->resizeColumnsToContents();
    if (favourite_model->rowCount() == 0) {
        CustomMessageBox("提示", "暂无收藏行程").exec();
    }
}

void ManagementWidget::showEvent(QShowEvent *event){
    QWidget::showEvent(event);
    choiceGroup->setExclusive(false);

    for (auto btn : choiceGroup->buttons()) {
        btn->setChecked(false);
        btn->setDown(false);
    }

    choiceGroup->setExclusive(true);
}

void ManagementWidget::on_Btn_loginregister_clicked()
{
    int page = ui->stackedWidget->currentIndex();

    if (!db.isConnected()) {
        qDebug() << "请检查连接！";
        return;
    }

    switch(page){
    case 1:{
        QModelIndexList selectedRow = ui->favourite_tb->selectionModel()->selectedRows();
        if (selectedRow.isEmpty()) {
            CustomMessageBox("错误", "请选择要删除的收藏航班！").exec();
            return;
        }

        QModelIndex selectedIndex = selectedRow.first();
        QString defavourite_flight_no = favourite_model->data(favourite_model->index(selectedIndex.row(), 0)).toString();
        QString defavourite_fpassenger_id = favourite_model->data(favourite_model->index(selectedIndex.row(), 2)).toString();

        qDebug() << "当前选择取消收藏航班号为：" << defavourite_flight_no;
        qDebug() << "当前选择取消收藏乘机人身份证号码为：" << defavourite_fpassenger_id;

        //点击“取消”直接返回
        if (CustomMessageBox("确认取消","确定要取消收藏吗",true).exec() != QDialog::Accepted) {
            return;
        }

        QString sql = "delete from favourite_order where flight_num =? and fpassenger_id=?";
        QSqlQuery query(personaldb);
        query.prepare(sql);
        query.addBindValue(defavourite_flight_no);
        query.addBindValue(defavourite_fpassenger_id);

        if(!query.exec()){
            qDebug() << "删除收藏航班失败";
            CustomMessageBox("错误","删除收藏航班失败").exec();
        }else{
            ui->Btn_mytour_2->click();
        }
        break;
    }
    case 2:{
        QModelIndexList selectedRow = ui->cancel_tb->selectionModel()->selectedRows();
        if (selectedRow.isEmpty()) {
            CustomMessageBox("错误", "请选择要取消的航班").exec();
            return;
        }

        QModelIndex selectedIndex = selectedRow.first();
        selected_order_num = cancel_model->data(cancel_model->index(selectedIndex.row(), 0)).toString();
        double selected_cancel_price = cancel_model->data(cancel_model->index(selectedIndex.row(), 6)).toDouble();

        qDebug() << "当前选择退票订单编号为：" << selected_order_num;

        //点击“取消”直接返回
        if (CustomMessageBox("确认取消",QString("确定要取消订单%1吗？取消费用为：%2").arg(selected_order_num).arg(selected_cancel_price),true).exec() != QDialog::Accepted) {
            return;
        }

        QString querySql = "SELECT flight_num, seat_type FROM order_info WHERE order_num=?";
        QSqlQuery query(personaldb);
        query.prepare(querySql);
        query.addBindValue(selected_order_num);

        if (query.exec() && query.next()) {
            QString flightNo = query.value(0).toString();
            QString seatType = query.value(1).toString();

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
                qDebug() << "恢复航班票数失败：" << updateTicketQuery.lastError().text();
            }
        }

        QString updateSql = "UPDATE order_info SET iscancel=1 WHERE order_num=?";
        QSqlQuery updateQuery(personaldb);
        updateQuery.prepare(updateSql);
        updateQuery.addBindValue(selected_order_num);

        if (updateQuery.exec()) {

            CustomMessageBox("成功", "正在核算返还金额...订单取消成功！").exec();
            //刷新表格
            on_Btn_mytour_3_clicked();
        } else {
            qDebug() << "取消订单失败：" << updateQuery.lastError().text();

            CustomMessageBox("错误", "订单取消失败！请联系客服修改！").exec();
        }

        break;
    }
    case 3:{
        QModelIndexList selectedRows = ui->change_tb->selectionModel()->selectedRows();
        if (selectedRows.isEmpty()) {
            CustomMessageBox("错误", "请选择要改签的订单！").exec();
            return;
        }
        QDate startDate = ui->dateTimeEdit->date();
        QDate endDate = startDate.addDays(1);
        if(startDate<QDate::currentDate()){
            CustomMessageBox("错误", "改签时间不可早于当前时间！").exec();
            return;
        }

        QModelIndex selectedIndex = selectedRows.first();
        selected_order_num = change_model->data(change_model->index(selectedIndex.row(), 0)).toString();
        qDebug() << "当前选择改签订单编号为：" << selected_order_num;


        //点击“取消”直接返回
        if (CustomMessageBox("确认改签",QString("确定要改签订单%1吗？").arg(selected_order_num),true).exec() != QDialog::Accepted) {
            return;
        }


        QString fromCity, toCity;
        QString changeSql = R"(
            select fi.city_from, fi.city_to
            from order_info oi
            inner join flight_info fi on oi.flight_num = fi.flight_no
            where oi.order_num=?
        )";

        QSqlQuery orderQuery(personaldb);
        orderQuery.prepare(changeSql);
        orderQuery.addBindValue(selected_order_num);

        if (!orderQuery.exec() || !orderQuery.next()) {
            CustomMessageBox("错误", "查询原订单信息失败！").exec();
            return;
        }

        city_from = orderQuery.value("city_from").toString();
        city_to = orderQuery.value("city_to").toString();


        emit signalChange(city_from, city_to, startDate, endDate, selected_order_num);

        this->hide();
        if (m_showWidget != nullptr) {
            m_showWidget->show();
            qDebug() << "改签:已显示ShowWidget页面";
        } else {
            qDebug() << "改签:错误, m_showWidget是空指针！";
            CustomMessageBox("错误", "页面跳转失败，请重试！").exec();
        }
        break;
    }
    case 4:
        ui->stackedWidget->setCurrentIndex(0);
        break;
    }
}
void ManagementWidget::on_schedule_tb_doubleClicked(const QModelIndex &index)
{
    qDebug() << "已选择订单，查看详细订单信息";
    ui->stackedWidget->setCurrentIndex(4);
    ui->Btn_loginregister->setText("返回");

    int selectedRow = index.row();
    if(selectedRow<0 || selectedRow>=schedule_model->rowCount()){
        qDebug() << "未选中有效订单！";
        CustomMessageBox("提示", "请先选中有效订单行").exec();
        return;
    }

    order_num = schedule_model->index(selectedRow, 0).data().toString();
    flight_num = schedule_model->index(selectedRow, 1).data().toString();
    fpassenger_name = schedule_model->index(selectedRow, 2).data().toString();
    ispaid = schedule_model->index(selectedRow, 3).data().toInt() != 0;
    isfinished = schedule_model->index(selectedRow, 4).data().toInt() != 0;
    iscancel = schedule_model->index(selectedRow, 5).data().toInt() != 0;
    city_from = schedule_model->index(selectedRow, 6).data().toString();
    city_to = schedule_model->index(selectedRow, 7).data().toString();

    ui->order_num_lb->setText("订单编号："+order_num);
    ui->flight_num_lb->setText("航班号："+flight_num);
    ui->fpassenger_name_lb->setText("乘机人："+fpassenger_name);
    ui->ispaid_lb->setText("支付状态："+QString(ispaid?"已支付":"未支付"));
    ui->isfinish_lb->setText("航班状态："+QString(isfinished?"已完成":"未完成"));
    ui->iscancel_lb->setText("订单是否取消："+QString(iscancel?"已取消":"未取消"));

    QString Sql1 = "select company, airport_from, airport_to, isTrans, time_begin, time_end, airport_trans, trans_begin, trans_end from flight_info where flight_no=?";
    QSqlQuery query1(personaldb);
    query1.prepare(Sql1);
    query1.addBindValue(flight_num);

    if(!query1.exec() || !query1.next()){
        qDebug() << "我的订单：未能查询航班相关信息，错误：" << query1.lastError().text();
        CustomMessageBox("错误","未能查询航班信息").exec();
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

    QString Sql2 = "select fpassenger_id, seat_type, price from order_info where order_num=?";
    QSqlQuery query2(personaldb);
    query2.prepare(Sql2);
    query2.addBindValue(order_num);

    if (!query2.exec() || !query2.next()){
        qDebug() << "我的订单：未能查询订单相关信息，错误：" << query2.lastError().text();
        CustomMessageBox("错误","未能查询订单").exec();
        seat_type = "未知";
        return;
    }

    fpassenger_id = query2.value(0).toString();
    seat_type = query2.value(1).toString();
    QString price = query2.value(2).toString();

    ui->company_lb->setText("航空公司："+company);
    ui->istrans_lb->setText("是否中转："+isTrans);
    ui->time_begin_lb->setText("起飞时间：" + time_begin.toString("yyyy-MM-dd HH:mm"));
    ui->time_end_lb->setText("到达时间：" + time_end.toString("yyyy-MM-dd HH:mm"));
    ui->seat_type_lb->setText("座位类型：" + seat_type);
    ui->fpassenger_id_lb->setText("身份证号码："+fpassenger_id);
    ui->city_from_lb->setText("出发机场："+airport_from);
    ui->city_to_lb->setText("目的机场："+airport_to);
    ui->price_lb->setText("订单价格：￥"+price);

    bool hasTrans = (isTrans == "是");
    ui->istrans_lb->setProperty("hasTrans", hasTrans);

    qDebug() << "中转信息 - hasTrans:" << hasTrans;
    qDebug() << "city_trans:" << airport_trans;
    qDebug() << "trans_begin:" << trans_begin.toString("yyyy-MM-dd HH:mm");
    qDebug() << "trans_end:" << trans_end.toString("yyyy-MM-dd HH:mm");
}

bool ManagementWidget::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == ui->istrans_lb) {
        if (event->type() == QEvent::Enter) {
            if (ui->istrans_lb->property("hasTrans").toBool()) {
                QString transCity = airport_trans.isEmpty() ? "无" : airport_trans;
                QString transBegin = trans_begin.isValid() ? trans_begin.toString("yyyy-MM-dd HH:mm") : "无";
                QString transEnd = trans_end.isValid() ? trans_end.toString("yyyy-MM-dd HH:mm") : "无";

                QString tip = QString("中转信息：\n中转机场：%1\n中转开始时间：%2\n中转结束时间：%3").arg(transCity).arg(transBegin).arg(transEnd);
                QPoint globalPos = ui->istrans_lb->mapToGlobal(QPoint(0, ui->istrans_lb->height()));
                ui->istrans_lb->setStyleSheet(R"(
                        QLabel {
                            color: #6A6480;
                        }
                        QToolTip {
                            background-color: #ffffff;
                            color: #6A6480;
                            border: 1px solid #6A6480;
                         }

                )");
                QToolTip::showText(globalPos, tip, ui->istrans_lb, QRect(), 30000);
            }
        }
        else if (event->type() == QEvent::Leave) {
            QToolTip::hideText();
        }
    }
    return QWidget::eventFilter(watched, event);
}

void ManagementWidget::setpage(){
    ui->stackedWidget->setCurrentIndex(5);
    ui->time->setVisible(false);
    ui->dateTimeEdit->setVisible(false);
    ui->label_3->setVisible(false);
    ui->Btn_loginregister->setVisible(false);
    return;
}
