#include "show.h"
#include "ui_show.h"
#include <QStyledItemDelegate>
#include <QLineEdit>
#include <QDateTime>
#include <QDebug>
#include "custommessagebox.h"
#include "pagestatemanager.h"

ShowWidget::ShowWidget(QWidget *parent,const QList<QVector<QVariant>>& mygo,const QList<QVector<QVariant>>& myback, sqlconnection& dbo, bool isChangeTicket)
    : QWidget(parent)
    , ui(new Ui::ShowWidget)
    ,go(mygo)
    ,back(myback)
    ,db(dbo)
    ,isChangeTicket(isChangeTicket)
{
    ui->setupUi(this);
    PageStateManager::getInstance()->registerPage(this);
    personaldb = db.getDB();
    ui->stackedWidget->setCurrentIndex(0);

    ui->Btn_pay->setChecked(false);  //取消默认选中

    if(isChangeTicket){
        ui->Btn_pay->setText("确认改签");
    }else{
        ui->Btn_pay->setText("立即支付");
    }

    QTableWidget* table=ui->tableWidget;
    showdata(table, go, false);
    initTableStyle(table);
    ui->Btn_firstpage->setVisible(false);
    ui->Btn_nextpage->setVisible(false);
    if(!back.isEmpty()){
        table=ui->tableWidget_back;
        showdata(table, back, false);
        initTableStyle(table);
        ui->Btn_firstpage->setVisible(true);
        ui->Btn_nextpage->setVisible(true);
    }
    connect(ui->Btn_nextpage, &QPushButton::clicked, this, &ShowWidget::gotoNextPage);
    connect(ui->Btn_firstpage, &QPushButton::clicked, this, &ShowWidget::gotoFirstPage);
}

ShowWidget::~ShowWidget()
{
    delete ui;
}

void ShowWidget::gotoFirstPage()
{
    ui->stackedWidget->setCurrentIndex(0);
}
void ShowWidget::gotoNextPage()
{
    ui->stackedWidget->setCurrentIndex(1);
}


class NoEditDelegate : public QStyledItemDelegate {
public:
    using QStyledItemDelegate::QStyledItemDelegate;

    QWidget *createEditor(QWidget*, const QStyleOptionViewItem&, const QModelIndex&) const override {
        return nullptr; // 禁止编辑
    }

    void paint(QPainter *painter,
               const QStyleOptionViewItem &option,
               const QModelIndex &index) const override
    {
        QStyleOptionViewItem opt(option);


        opt.state &= ~QStyle::State_HasFocus;

        QStyledItemDelegate::paint(painter, opt, index);
    }
};


void ShowWidget::on_Btn_back_clicked()
{
    if (isChangeTicket) {
        emit signalBackToManagement();
    } else {
        emit signalBackToBook();
    }
    this->close();
    qDebug() << "back";
    qDebug() << "*****";
}

//将数据库中的时间只取小时分钟
QString changedate(const QString& time){
    QDateTime datetime=QDateTime::fromString(time,"yyyy-MM-ddTHH:mm:ss.zzz");
    if(!datetime.isValid()){
        return "";
    }
    return datetime.time().toString("HH:mm");
}

//判断到达时间是否跨天
QString isbeyond(const QString& time_begin,const QString& time_end){
    QDateTime begin=QDateTime::fromString(time_begin,"yyyy-MM-ddTHH:mm:ss.zzz");
    QDateTime end=QDateTime::fromString(time_end,"yyyy-MM-ddTHH:mm:ss.zzz");
    if(!begin.isValid()||!end.isValid()){
        return " ";
    }
    int days=begin.daysTo(end);
    if(days>0){
        return QString("(+%1)").arg(days);
    }
    return "";
}

void ShowWidget::showdata(QTableWidget* table,const QList<QVector<QVariant>>&go, bool showEmptyTip){
    table->clearContents();
    if(go.isEmpty()){
        if (showEmptyTip) {
            CustomMessageBox("警告","未找到合适的航班！").exec();
        }
        return ;
    }
    //设置字体
    QFont myfont;
    myfont.setPointSize(16);
    myfont.setFamily("Microsoft YaHei");

    table->setRowCount(go.size());

    for (int r = 0; r < go.size(); r++) {
        const auto &rec = go[r];
        QString flight_no=rec[0].toString();
        QString airport_from=rec[10].toString();
        QString airport_to=rec[11].toString();
        QString time_begin=rec[3].toString();
        QString time_end=rec[4].toString();
        QString isTrans=rec[5].toString();
        QString price=rec[6].toString();
        QString plane_size=rec[13].toString();
        QString airport_trans;
        QString trans_city;
        QString trans_begin;
        QString trans_end;
        QString tooltip;

        QString begin=changedate(time_begin);
        QString end=changedate(time_end)+isbeyond(time_begin,time_end);

        if(isTrans=="是"){
            trans_city=rec[7].toString();
            trans_begin=rec[8].toString();
            trans_end=rec[9].toString();
            airport_trans=rec[12].toString();
            trans_begin=changedate(trans_begin)+isbeyond(time_begin,trans_begin);
            trans_end=changedate(trans_end)+isbeyond(time_begin,trans_end);
            tooltip =QString("中转城市：%1\n到达时间：%2\n起飞时间：%3")
                          .arg(trans_city)
                          .arg(trans_begin)
                          .arg(trans_end);
        }

        if(plane_size=="大"){
            price=QString::number(price.toInt()-120);
        }else{
            price=QString::number(price.toInt()-70);
        }

        QList<QString> rowData = {flight_no,airport_from,airport_to,begin,end,isTrans,price};

        for (int c = 0; c < rowData.size(); c++) {
            QTableWidgetItem* item = new QTableWidgetItem(rowData[c]);
            item->setFont(myfont);
            if(isTrans=="是"){
                item->setToolTip(tooltip);
            }
            table->setItem(r, c, item);
        }
    }

    // 统一设置行高
    for (int r = 0; r < table->rowCount(); r++) {
        table->setRowHeight(r, 40);
    }


}

void ShowWidget::initTableStyle(QTableWidget* table)
{
    //滑动设置
    table->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    table->verticalScrollBar()->setSingleStep(20);

    //去掉点击的白框框
    table->setItemDelegate(new NoEditDelegate(ui->tableWidget));

    //去掉右键点击滑动栏出现的菜单
    table->verticalScrollBar()->setContextMenuPolicy(Qt::NoContextMenu);

    //样式设置
    table->setStyleSheet(R"(
        /*tablewidget*/
        QTableWidget {
            border: none;
            background-color: transparent;
            gridline-color: transparent;
        }

        /*表头*/
        QHeaderView::section {
            background-color: transparent;
            color: white;
            font-size: 20px;
            font-weight: bold;
            border: none;
            padding: 8px;
            text-align: center;
        }

        QTableWidget::item {
            padding: 8px;
            color: white;
            background-color: transparent;
        }

        /* 鼠标悬停（hover）变亮 */
        QTableWidget::item:hover {
            background-color: rgba(255, 255, 255, 0.3);
        }

        /* 点击后（selected）只微微变暗，不要蓝色背景 */
        QTableWidget::item:selected {
            background-color: rgba(255, 255, 255, 0.25);
            color: rgb(142, 107, 158);
            border: none;
        }
        /*去掉焦点框*/
        QTableWidget::item:focus {
            outline: none;
        }
        /*滑动栏*/
        QScrollBar:vertical {
            width: 10px;
            background: transparent;
            margin: 0px;
        }

        QScrollBar::handle:vertical {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
            stop:0 #e4c6e4, stop:1 #d0a2cd);
            border-radius: 5px;
            min-height: 30px;
        }

        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {
            height: 0px;
        }

        QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical {
            background: transparent;
        }
        QLineEdit {
            border: none !important;
            outline: none !important;
            background: transparent;
        }
    )");

    //选中一整行
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    //不能多选
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    //去掉序号
    table->verticalHeader()->setVisible(false);
    //自动拉伸
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    table->setStyleSheet(table->styleSheet() +
                         "QToolTip {"
                         "   background-color: #ffffff;"
                         "   color: #6A6480;"
                         "   border: 1px solid #6A6480;"
                         "}");

}

void ShowWidget::queryChangeFlight(const QString& city_from, const QString& city_to, const QDate& startDate, const QDate& endDate){

    QList<QVector<QVariant>> changeFlightList;
    QString sql = R"(
        SELECT
            flight_no,
            city_from,
            city_to,
            time_begin,
            time_end,
            isTrans,
            price,
            city_trans,
            trans_begin,
            trans_end,
            airport_from,
            airport_to,
            airport_trans,
            plane_size
        FROM flight_info
        WHERE
            city_from=?
            AND city_to=?
            AND time_begin BETWEEN ? AND ?
            AND (ticket+vip_ticket)>0
    )";

    QSqlQuery query(personaldb);
    if (query.isActive()) {
        query.finish();  //结束上一个活跃查询
    }
    query.clear();

    query.prepare(sql);
    query.addBindValue(city_from);
    query.addBindValue(city_to);
    query.addBindValue(startDate.toString("yyyy-MM-dd"));
    query.addBindValue(endDate.toString("yyyy-MM-dd"));

    qDebug() << "执行SQL：" << query.executedQuery();  // 查看实际执行的SQL

    // 执行查询
    if (query.exec()) {
        while (query.next()) {
            QVector<QVariant> flightData;
            flightData << query.value("flight_no")
                       << query.value("city_from")
                       << query.value("city_to")
                       << query.value("time_begin")
                       << query.value("time_end")
                       << query.value("isTrans")
                       << query.value("price")
                       << query.value("city_trans")
                       << query.value("trans_begin")
                       << query.value("trans_end")
                       << query.value("airport_from")
                       << query.value("airport_to")
                       << query.value("airport_trans")
                       << query.value("plane_size");
            changeFlightList.append(flightData);
        }
    } else {
        qDebug() << "改签航班查询失败";
        CustomMessageBox("错误", "查询改签航班失败！").exec();
        return;
    }

    //刷新表格显示改签航班
    QTableWidget* table = ui->tableWidget;
    showdata(table, changeFlightList,true);
    initTableStyle(table);

    //隐藏(改签:只显示单程）
    ui->tableWidget_back->setVisible(false);
    ui->Btn_firstpage->setVisible(false);
    ui->Btn_nextpage->setVisible(false);
}

void ShowWidget::onReceiveChange(const QString& city_from, const QString& city_to, const QDate& startDate, const QDate& endDate, QString selected_order_num)
{
    qDebug() << "收到改签信号：" << city_from << "→" << city_to;
    qDebug() << "查询日期：" << startDate.toString() << "~" << endDate.toString();
    isChangeTicket = true;
    originalOrderNo = selected_order_num;
    this->show();
    this->activateWindow();
    queryChangeFlight(city_from, city_to, startDate, endDate);
}

void ShowWidget::on_Btn_pay_clicked()
{
    QString go_no;
    QString back_no="";

    //去程
    int row_go=ui->tableWidget->currentRow();
    if(row_go<0){
        CustomMessageBox("提示", "请选择去程航班！").exec();
        return;
    }
    go_no=ui->tableWidget->item(row_go,0)->text();//获取航班号

    //返程
    if (!back.isEmpty()) {
        int row_back=ui->tableWidget_back->currentRow();
        if(row_back<0){
            CustomMessageBox("提示", "请选择返程航班！").exec();
            return;
        }
        back_no=ui->tableWidget_back->item(row_back, 0)->text();

        //判断时间
        QString go_end_time=ui->tableWidget->item(row_go,4)->text();
        QString back_begin_time=ui->tableWidget_back->item(row_back,3)->text();
        QDateTime go_end=QDateTime::fromString(go_end_time, "HH:mm");
        QDateTime back_begin=QDateTime::fromString(back_begin_time, "HH:mm");
        qDebug()<<go_end;
        qDebug()<<back_begin;
        if(go_end>=back_begin){
            CustomMessageBox("提示", "去程到达时间不可晚于返程出发时间").exec();
            return;
        }
    }
    this->pw=new PayWidget(db, go_no, back_no, isChangeTicket, originalOrderNo, nullptr);
    qDebug() << "ShowWidget:付款按钮被触发";
    connect(pw,&PayWidget::signalBackToShow,this,&ShowWidget::show, Qt::UniqueConnection);
    this->hide();
    qDebug()<<"back";
    qDebug()<<"*****";
    pw->show();
}


