#include "register.h"
#include "ui_register.h"
#include"login.h"
#include"custommessagebox.h"
#include "pagestatemanager.h"
#include<QSqlQuery>
RegisterWidget::RegisterWidget(QWidget *parent,sqlconnection& dbo)
    : QWidget(parent)
    , ui(new Ui::RegisterWidget)
    ,db(dbo)
{
    ui->setupUi(this);
    PageStateManager::getInstance()->registerPage(this);
    personaldb=db.getDB();
    connect(ui->Btn_register_2, &QPushButton::clicked, this, [=]() {
        this->close();
        LoginWidget *lg = new LoginWidget(nullptr,db);
        lg->show();
    });
    connect(ui->name, &QLineEdit::textChanged, this,&RegisterWidget:: update_info);
    connect(ui->id, &QLineEdit::textChanged, this, &RegisterWidget::update_info);
    ui->pw->setVisible(false);
    ui->check_pw->setVisible(false);
    ui->change_pw->setVisible(false);
}

RegisterWidget::~RegisterWidget()
{
    delete ui;
}
void RegisterWidget::update_info(){
    id_confirm=false;
}
void RegisterWidget::on_Btn_register_clicked()
{
    //获取数据
    QString username=ui->Btn_register_name->text().trimmed();
    QString id=ui->Btn_register_ID->text().trimmed();
    QString phone=ui->Btn_register_phone->text().trimmed();
    QString password=ui->Btn_register_mima->text().trimmed();
    QString checkpassword=ui->Btn_register_sure->text().trimmed();
    //输入不为空
    if(username.isEmpty()||id.isEmpty()||phone.isEmpty()||password.isEmpty()||checkpassword.isEmpty()){
        CustomMessageBox("警告", "用户名、身份证、手机号、密码不能为空！").exec();
        return ;
    }
    if(!isphonevalid(phone)){
        CustomMessageBox("警告","请输入合法的手机号！").exec();
    }
    if(id==QString("000000")){
        //密码是否一致
        if(password!=checkpassword){
            CustomMessageBox("警告", "两次输入的密码不一致！").exec();
            ui->Btn_register_mima->clear();
            ui->Btn_register_sure->clear();
            return ;
        }
        //密码前缀是否合规
        QString key=password.left(3);
        if(key!="@@@"){
            CustomMessageBox("警告", "密码前缀不正确！").exec();
        }
        //调用数据库注册
        bool registerSuccess=registerstaff(username,phone,password);
        if (registerSuccess){
            CustomMessageBox("提示","注册成功！请登录～").exec();
            emit backToLogin();
            this->hide();
            qDebug()<<"home";
            qDebug()<<"*****";
        } else {
            CustomMessageBox("警告", "注册失败！手机号已存在或数据库异常～").exec();
        }
    }else{
        //身份证合法
        if(!isidvalid(id)){
            CustomMessageBox("警告","请输入合法的身份证号").exec();
            ui->Btn_register_ID->clear();
            return ;
        }
        //密码是否一致
        if(password!=checkpassword){
            CustomMessageBox( "警告", "两次输入的密码不一致！").exec();
            ui->Btn_register_mima->clear();
            ui->Btn_register_sure->clear();
            return ;
        }
        //调用数据库注册
        //当前日期
        QDate currentDate = QDate::currentDate();
        int currentYear = currentDate.year();
        int currentMonth = currentDate.month();
        int currentDay = currentDate.day();
        //身份证日期
        QString birth=id.mid(6,8);
        int birthYear = birth.left(4).toInt();
        int birthMonth = birth.mid(4, 2).toInt();
        int birthDay = birth.right(2).toInt();
        int age = currentYear - birthYear;
        if (currentMonth < birthMonth || (currentMonth == birthMonth && currentDay < birthDay)) {
            age--;
        }
        if(age<0||age>150) {
            CustomMessageBox("警告","用户年龄异常").exec();
            return;
        }
        int sex=id.mid(16,1).toInt();
        bool registerSuccess=registeruser(username,password,id,phone,static_cast<quint8>(age),(sex%2==1)?"男":"女");
        if (registerSuccess){
            CustomMessageBox("提示","注册成功！请登录～").exec();
            emit backToLogin();
            this->hide();
            qDebug()<<"home";
            qDebug()<<"*****";

        } else {
            CustomMessageBox( "警告", "注册失败！请检查信息是否有误").exec();
        }
    }
}


//密码加密函数
QString RegisterWidget::changepassword(const QString& password){
    QCryptographicHash hash(QCryptographicHash::Md5);
    hash.addData(password.toUtf8());
    return hash.result().toHex().toUpper();
}

//验证身份证号是否合法
bool RegisterWidget::isidvalid(const QString& id){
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

//手机号是否合法
bool RegisterWidget::isphonevalid(const QString& phone){
    //11位
    if(phone.length()!=11){
        return false;
    }
    //检查是否全为数字
    for(int i=0;i<11;i++){
        if(!phone.at(i).isDigit()){
            return false;
        }
    }
    QString begin_number=phone.left(2);
    if(begin_number!="13"&&begin_number!="14"&&begin_number!="15"&&begin_number!="16"&&begin_number!="17"&&begin_number!="18"&&begin_number!="19"){
        return false;
    }
    return true;
}

//检查身份证号是否存在
bool RegisterWidget::isid_exist(const QString& id){
    if(!db.isConnected()){
        qDebug() << "请检查连接！";
        return false;
    }
    QString sql="SELECT id FROM `passenger_info` WHERE id = ?";
    QSqlQuery query(personaldb);
    query.prepare(sql);
    query.addBindValue(id);
    if (!query.exec()) {
        qDebug() << "身份证号校验失败：SQL 执行失败！错误信息：" << query.lastError().text();
        return true;
    }
    return query.next();
}

//检查手机号是否存在
bool RegisterWidget::isphone_exist(const QString& phone){
    if(!db.isConnected()){
        qDebug() << "请检查连接！";
        return false;
    }
    QString sql="SELECT phone FROM `passenger_info` WHERE phone = ?";
    QSqlQuery query(personaldb);
    query.prepare(sql);
    query.addBindValue(phone);
    if (!query.exec()) {
        qDebug() << "手机号校验失败：SQL 执行失败！错误信息：" << query.lastError().text();
        return true;
    }
    return query.next();
}

//用户注册接口
bool RegisterWidget::registeruser(const QString&username,const QString& password,const QString& id,const QString& phone,quint8 age,const QString& sex){
    if(!db.isConnected()){
        qDebug()<<"注册失败：请检查连接！";
        return false;
    }
    //检查身份证号是否已经存在
    if(isid_exist(id)){
        qDebug()<<"注册失败：该身份证号"<<id<<"已存在！";
        return false;
    }
    //检查手机号是否存在
    if(isphone_exist(phone)){
        qDebug()<<"注册失败：改手机号"<<phone<<"已存在！";
        return false;
    }
    QString sql = "INSERT INTO `passenger_info` (name,id,phone,age,sex,password) VALUES (?, ?, ?, ?, ?, ?)";
    QSqlQuery query(personaldb);
    query.prepare(sql);
    query.addBindValue(username);
    query.addBindValue(id);
    query.addBindValue(phone);
    query.addBindValue(age);
    query.addBindValue(sex);
    query.addBindValue(changepassword(password));
    if (query.exec()) {
        qDebug() << "注册成功！用户名：" << username << "，身份证号：" << id;
    } else {
        qDebug() << "注册失败：SQL 执行失败！错误信息：" << query.lastError().text();
        return false;
    }

    //得到passenger_num
    QString num_sql="SELECT passenger_num FROM passenger_info WHERE id=?";
    QSqlQuery num_query(personaldb);
    num_query.prepare(num_sql);
    num_query.addBindValue(id);
    if(!num_query.exec()){
        qDebug()<<"查询passenger_num错误"<<num_query.lastError().text();
        return true;
    }
    num_query.next();
    QString passenger_num=num_query.value("passenger_num").toString();
    //增加一个乘机人
    QString sql_ = "insert into selected_passenger values (?,?,?)";

    QSqlQuery query_(personaldb);
    query_.prepare(sql_);
    query_.addBindValue(passenger_num);
    query_.addBindValue(username);
    query_.addBindValue(id);

    if (!query_.exec()) {
        qDebug() << "乘机人员加入失败：" << query.lastError().text();;
        CustomMessageBox("错误", "新乘机人员添加失败").exec();
    }else{
        qDebug()<<"乘机人添加成功！";
    }
    return true;
}

//管理员注册接口
bool RegisterWidget::registerstaff(const QString& name,const QString& phone,const QString& password){
    if(!db.isConnected()){
        qDebug()<<"注册失败：请检查连接！";
        return false;
    }
    //检查手机号是否存在
    QString phone_sql="SELECT phone FROM `staff_info` WHERE phone=?";
    QSqlQuery phone_query(personaldb);
    phone_query.prepare(phone_sql);
    phone_query.addBindValue(phone);
    if (!phone_query.exec()) {
        qDebug() << "手机号校验失败：SQL 执行失败！错误信息：" <<phone_query.lastError().text();
        return false;
    }
    if(phone_query.next()){
        qDebug()<<"注册失败：改手机号"<<phone<<"已存在！";
        return false;
    }
    QString sql = "INSERT INTO `staff_info` (name,phone,password) VALUES (?, ?, ?)";
    QSqlQuery query(personaldb);
    query.prepare(sql);
    query.addBindValue(name);
    query.addBindValue(phone);
    query.addBindValue(changepassword(password));
    if (query.exec()) {
        qDebug() << "注册成功！用户名：" << name << "，手机号：" << phone;
        return true;
    } else {
        qDebug() << "注册失败：SQL 执行失败！错误信息：" << query.lastError().text();
        return false;
    }
    return true;
}
//跳转页面
void RegisterWidget::showRegisterPage()
{
    ui->stackedWidget->setCurrentIndex(1);
}

void RegisterWidget::showForgetPwPage()
{
    ui->stackedWidget->setCurrentIndex(0);
}


void RegisterWidget::on_confirm_clicked()
{
    QString name=ui->name->text().trimmed();
    QString id=ui->id->text().trimmed();
    QString phone=ui->phone->text().trimmed();
    if(name.isEmpty()||id.isEmpty()||phone.isEmpty()){
        CustomMessageBox("警告","姓名、身份证、手机号均不能为空！").exec();
        return;
    }
    if(!isidvalid(id)){
        CustomMessageBox("警告","请输入合法的身份证！").exec();
        return;
    }
    if(!isphonevalid(phone)){
        CustomMessageBox("警告","请输入合法的手机号！").exec();
        return;
    }
    if(!isid_exist(id)){
        CustomMessageBox("警告","该身份证未注册！").exec();
        return;
    }
    if(!isphone_exist(phone)){
        CustomMessageBox("警告","该手机号未注册！").exec();
        return;
    }
    //核对信息
    QString sql="SELECT phone,name FROM `passenger_info` WHERE id=?";
    QSqlQuery query(personaldb);
    query.prepare(sql);
    query.addBindValue(id);
    if (!query.exec()) {
        qDebug() << "SQL 执行失败！错误信息：" <<query.lastError().text();
        return ;
    }
    if(!query.next()){
        CustomMessageBox("警告","未查询到该身份证对应的信息！").exec();
        return;
    }
    QString data_name=query.value("name").toString();
    QString data_phone=query.value("phone").toString();
    if(data_name!=name||data_phone!=phone){
        CustomMessageBox("警告","身份信息核对错误！").exec();
        return;
    }
    CustomMessageBox("提示","身份信息核对成功！").exec();
    id_confirm=true;
    ui->pw->setVisible(true);
    ui->check_pw->setVisible(true);
    ui->change_pw->setVisible(true);
    return;
}


void RegisterWidget::on_change_pw_clicked()
{
    QString pw=ui->pw->text().trimmed();
    QString check_pw=ui->check_pw->text().trimmed();
    QString id=ui->id->text().trimmed();
    if(pw.isEmpty()||check_pw.isEmpty()){
        CustomMessageBox("警告","密码不能为空！").exec();
        return;
    }
    if(!id_confirm){
        CustomMessageBox("警告","请先核对身份信息！").exec();
        return;
    }
    if(pw!=check_pw){
        CustomMessageBox("警告","两次输入密码不一致！").exec();
        return;
    }
    QString sql = "UPDATE passenger_info SET password =? WHERE id =? ";
    QSqlQuery query(personaldb);

    if(!query.prepare(sql)){
        qDebug() << "SQL 执行失败！错误信息：" <<query.lastError().text();
        return ;
    }
    query.addBindValue(changepassword(pw));
    query.addBindValue(id);

    if (query.exec())
    {
        CustomMessageBox("提示","密码修改成功！").exec();
        ui->pw->clear();
        ui->check_pw->clear();
        ui->name->clear();
        ui->id->clear();
        ui->phone->clear();
    }
    else
    {
        qDebug() << "SQL 执行失败！错误信息：" <<query.lastError().text();
        return ;
    }

}
