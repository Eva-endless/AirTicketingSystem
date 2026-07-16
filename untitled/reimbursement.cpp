#include "reimbursement.h"
#include "ui_reimbursement.h"
#include"sqlconnection.h"
#include"login.h"
#include"custommessagebox.h"
#include "pagestatemanager.h"
#include <QFont>
#include <QDate>
#include <QPageSize>
#include<QFileDialog>
ReimbursementWidget::ReimbursementWidget(QWidget *parent,sqlconnection& dbo)
    : QWidget(parent)
    , ui(new Ui::ReimbursementWidget)
    ,btnGroup(new QButtonGroup(this))
    ,db(dbo)
{
    ui->setupUi(this);
    PageStateManager::getInstance()->registerPage(this);
    personaldb=db.getDB();
    passenger_num=LoginWidget::getNum();
    ui->person->setCheckable(true);
    ui->firm->setCheckable(true);
    btnGroup->addButton(ui->person,0);
    btnGroup->addButton(ui->firm,1);
    btnGroup->setExclusive(true);
    connect(btnGroup, QOverload<QAbstractButton *>::of(&QButtonGroup::buttonClicked),
            this, [this](QAbstractButton *button) {
                if (button == ui->person) {
                    updateFormType(0);  // 单程
                } else if (button == ui->firm) {
                    updateFormType(1);  // 往返
                }
            });
    updateFormType(2);
}

ReimbursementWidget::~ReimbursementWidget()
{
    delete ui;
}

//加载订单
void ReimbursementWidget::load_userorder(){
    ui->comboBox->clear();
    QDateTime now=QDateTime::currentDateTime();
    passenger_num=passenger_num.trimmed();
    QSqlQuery query(personaldb);
    QString sql = QString("SELECT o.order_num,o.flight_num,f.city_from,f.city_to,f.city_trans,f.time_begin,p.name,o.fpassenger_name,o.seat_no,o.seat_type,f.plane_size "
                          "FROM order_info o "
                          "JOIN flight_info f ON o.flight_num=f.flight_no "
                          "JOIN passenger_info p ON o.passenger_num=p.passenger_num "
                          "WHERE o.passenger_num=%1 "
                          "AND o.isfinished=1 "
                          "AND o.iscancel=0").arg(passenger_num);


    if (!query.exec(sql)) {
        qDebug() << "SQL 执行失败：" << query.lastError().text();
        qDebug() << "ODBC 错误码：" << query.lastError().nativeErrorCode();
        return;
    }
    isempty=true;
    while(query.next()){
        isempty=false;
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
                               "%7"
                               ).arg(flight_no).arg(name)
                           .arg(city_from).arg(city_to)
                           .arg(trans_info)
                           .arg(time_begin.toString("yyyy-MM-dd HH:mm"))
                           .arg(seat_type);
        QString data=QString("%1|%2|%3|%4").arg(flight_no).arg(seat_type).arg(size).arg(order_num);
        ui->comboBox->addItem(show,data);
    }
    if(isempty){
        CustomMessageBox("警告","当前没有可报销的订单！").exec();
        ui->Btn_back->click();
    }

}

void ReimbursementWidget::on_Btn_back_clicked()
{
    emit signalBackToHome();
    this->close();
    qDebug()<<"back";
    qDebug()<<"*****";
}


void ReimbursementWidget::on_Btn_sure_clicked()
{
    if(isempty){
        CustomMessageBox("警告","当前没有可报销的订单！").exec();
        return;
    }
    if(ui->Btn_business->isChecked()){
        type=ui->Btn_business->text();
    }
    if(ui->Btn_learn->isChecked()){
        type=ui->Btn_learn->text();
    }
    if(ui->Btn_jingji->isChecked()){
        type=ui->Btn_jingji->text();
    }
    if(ui->Btn_tuanjian->isChecked()){
        type=ui->Btn_tuanjian->text();
    }
    if(type.isEmpty()){
        CustomMessageBox("警告","请选择报销类型！").exec();
        return;
    }
    generateFlightReceiptPDF();
}

// 绘制灰底区段标题
void ReimbursementWidget::drawSectionTitle(QPainter &p, int x, int &y, int width, const QString &title)
{
    p.fillRect(x, y, width, 40, QColor(230, 230, 230));
    p.setFont(QFont("Microsoft YaHei", 12, QFont::Bold));
    p.drawText(x + 10, y + 27, title);
    y += 50;
}

// 绘制两列表格
void ReimbursementWidget::drawTableRow(QPainter &p, int x, int &y, int colW,const QString &left1, const QString &right1,const QString &left2, const QString &right2)
{
    int rowH = 35;

    // 整行外边框
    p.drawRect(x, y, colW * 2, rowH);

    //分割线
    p.drawLine(x + colW, y, x + colW, y + rowH);

    p.setFont(QFont("Microsoft YaHei", 10));

    //第一列
    p.drawText(x + 10, y + 23, left1);
    p.drawText(x + colW / 2, y + 23, right1);

    //第二列
    p.drawText(x + colW + 10, y + 23, left2);
    p.drawText(x + colW + colW / 2, y + 23, right2);

    y += rowH;
}


//打印订单
void ReimbursementWidget::generateFlightReceiptPDF(){
    //获取数据
    QString data = ui->comboBox->currentData().toString();
    QStringList list = data.split("|");
    //首次加载list为空
    if (list.size() < 4) {
        qDebug() << "data=" << data << "，split后长度=" << list.size();
        return;
    }
    QString flight_no=list[0];
    QString seat_type=list[1];
    QString order_no=list[3];
    QString sql=QString("SELECT o.flight_num,o.fpassenger_name,o.fpassenger_id,o.price,f.airport_from,f.airport_to,f.company,f.time_begin,f.time_end,f.istrans,f.airport_trans,f.plane_size "
                  "FROM order_info o "
                  "JOIN flight_info f ON o.flight_num=f.flight_no "
                  "WHERE o.order_num=%1").arg(order_no);
    QSqlQuery query(personaldb);
    if (!query.exec(sql)) {
        qDebug() << "SQL 执行失败：" << query.lastError().text();
        qDebug() << "ODBC 错误码：" << query.lastError().nativeErrorCode();
        return;
    }
    query.next();
    QString name=query.value("fpassenger_name").toString();
    QString id=query.value("fpassenger_id").toString();
    QString price=query.value("price").toString();
    QString airport_from=query.value("airport_from").toString();
    QString airport_to=query.value("airport_to").toString();
    QString company=query.value("company").toString();
    QDateTime time_begin=query.value("time_begin").toDateTime();
    QDateTime time_end=query.value("time_end").toDateTime();
    QString istrans=query.value("istrans").toString();
    QString plane_size=query.value("plane_size").toString();
    if(istrans=="是"){
        QString airport_trans=query.value("airport_trans").toString();
    }

    QString firmname=ui->firmname->text().trimmed();
    QString tax_number=ui->tax_number->text().trimmed();
    QString firm_number=ui->firm_number->text().trimmed();
    QString nametype;
    if(!ui->firmname->isVisible()){
        CustomMessageBox("警告","请选择发票抬头！").exec();
        return;
    }
    if(!ui->tax_number->isVisible()){
        if(firmname.isEmpty()){
            CustomMessageBox("警告","请输入个人姓名！").exec();
            return;
        }
        if(firm_number.isEmpty()){
            CustomMessageBox("警告","请输入个人电话！").exec();
            return;
        }
        nametype="开票人姓名";
    }
    else{
        if(firmname.isEmpty()){
            CustomMessageBox("警告","请输入企业姓名！").exec();
            return;
        }
        if(tax_number.isEmpty()){
            CustomMessageBox("警告","请输入企业税号！").exec();
            return;
        }
        if(firm_number.isEmpty()){
            CustomMessageBox("警告","请输入企业电话！").exec();
            return;
        }
        nametype="企业名称";
    }

    QString file=QFileDialog::getSaveFileName(
        nullptr,
        "保存报销单 PDF",
        QDir::homePath(),
        "PDF Files (*.pdf)"
        );
    // 用户取消
    if (file.isEmpty()) {
        return;
    }

    QPrinter printer(QPrinter::ScreenResolution);//高分辨率图像会被切片？奇怪
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(file);
    //A4
    printer.setPageSize(QPageSize(QPageSize::A4));
    //设置页边距
    printer.setPageMargins(QMarginsF(20, 20, 20, 20));

    QPainter p(&printer);
    if (!p.isActive()) return;

    QRectF page = printer.pageRect(QPrinter::Point);

    p.setFont(QFont("Microsoft YaHei", 22, QFont::Bold));


    //标题
    QRectF titleRect(
        page.left()+20,
        page.top()-50,
        page.width(),
        60
        );

    p.drawText(titleRect, Qt::AlignCenter, "逸仙航班电子报销凭证");

    int x=30;
    int y=120;
    int width=300;

    //基本信息
    drawSectionTitle(p, x, y, width*2, "一、基本信息");
    drawTableRow(p, x, y, width, "报销凭证编号", order_no, "生成日期", QDate::currentDate().toString("yyyy-MM-dd"));
    drawTableRow(p, x, y, width, "打印单位", "逸仙航班票务系统","报销类型",type);

    y += 30;

    //乘客信息
    drawSectionTitle(p, x, y, width*2, "二、乘客信息");
    drawTableRow(p, x, y, width, "乘客姓名", name, "证件号码", id);

    y += 30;

    //开票人

    drawSectionTitle(p, x, y, width*2, "三、开票人信息");
    if(nametype=="开票人姓名"){
        drawTableRow(p, x, y, width,nametype, firmname,"开票人电话",firm_number);
    }else{
        drawTableRow(p, x, y, width,nametype, firmname,"企业电话",firm_number);
        drawTableRow(p, x, y, width,"企业税号",tax_number,"","");
    }

    y+=30;

    //航班信息
    drawSectionTitle(p, x, y, width*2, "四、航班信息");
    drawTableRow(p, x, y, width, "航班号", flight_no, "航空公司", company);
    drawTableRow(p, x, y, width, "出发机场", airport_from+"机场", "到达机场", airport_to+"机场");
    drawTableRow(p, x, y, width, "起飞时间", time_begin.toString("yyyy-MM-dd HH:mm"), "到达时间", time_end.toString("yyyy-MM-dd HH:mm"));
    drawTableRow(p, x, y, width, "舱位",seat_type,"","");

    y += 30;

    //费用信息
    drawSectionTitle(p, x, y, width*2, "五、费用信息");
    int extra;
    if(plane_size=="大"){
        extra=120;
    }else{
        extra=70;
    }
    QString Fare=QString::number(price.toInt()-extra);
    drawTableRow(p, x, y, width,"票价", Fare+"人民币", "机建燃油附加费", QString::number(extra)+"人民币");
    drawTableRow(p, x, y, width,"总金额", price+"人民币","","");

    y += 60;

    //页脚
    p.setFont(QFont("Microsoft YaHei", 9));
    p.drawText(x, y,
               "此报销凭证由系统自动生成，仅用于企业报销。\n"
               "如需验证，请联系逸仙航空票务中心。");

    p.end();
    CustomMessageBox("提示","报销凭证已保存到"+file).exec();
    return;
}

void ReimbursementWidget::updateFormType(int type)
{
    if(type==0)
    {
        ui->person->setChecked(true);
        ui->firm->setChecked(false);
        ui->firmname->clear();
        ui->firm_number->clear();
        ui->tax_number->clear();
        ui->firmname->setPlaceholderText("请输入个人名称");
        ui->firm_number->setPlaceholderText("请输入个人电话");
        ui->firm_number->setVisible(true);
        ui->firmname->setVisible(true);
        ui->tax_number->setVisible(false);
    }
    if(type==1)
    {
        ui->person->setChecked(false);
        ui->firm->setChecked(true);
        ui->firmname->clear();
        ui->firm_number->clear();
        ui->tax_number->clear();
        ui->firmname->setPlaceholderText("请输入企业名称");
        ui->firm_number->setPlaceholderText("请输入企业电话");
        ui->firm_number->setVisible(true);
        ui->firmname->setVisible(true);
        ui->tax_number->setVisible(true);
    }
    if(type==2)
    {
        btnGroup->setExclusive(false);
        ui->person->setChecked(false);
        ui->firm->setChecked(false);
        ui->firmname->clear();
        ui->firm_number->clear();
        ui->tax_number->clear();
        ui->firm_number->setVisible(false);
        ui->firmname->setVisible(false);
        ui->tax_number->setVisible(false);
    }
}
