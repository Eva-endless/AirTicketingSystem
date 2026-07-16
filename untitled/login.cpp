#include "login.h"
#include "ui_login.h"
#include"custommessagebox.h"
#include "pagestatemanager.h"
#include<QDir>
#include <QProcess>
QString LoginWidget::passenger_num = "";
LoginWidget::LoginWidget(QWidget *parent,sqlconnection& dbo)
    : QWidget(parent)
    , ui(new Ui::LoginWidget)
    ,db(dbo)
{
    ui->setupUi(this);
    PageStateManager::getInstance()->registerPage(this);
    this->rw=new RegisterWidget(parent,db);
    this->hw=new HomeWidget(nullptr,db);
    connect(rw, &RegisterWidget::backToLogin, this, [=](){
        this->show();
    });

    personaldb=db.getDB();
};
LoginWidget::~LoginWidget()
{
    delete ui;
}

void LoginWidget::on_Btn_loginregister_clicked()
{
    this->hide();
    qDebug() <<"register......";
    qDebug() <<"*****";
    rw->show();
    rw->showRegisterPage();
}

void LoginWidget::on_Btn_login_clicked()
{
    //获取数据
    QString phone=ui->Btn_loginphone->text().trimmed();
    QString password=ui->Btn_loginkey->text().trimmed();
    //输入不为空
    if(phone.isEmpty()||password.isEmpty()){
        CustomMessageBox("警告","手机号、密码不能为空！").exec();
        return ;
    }
    //手机号是否合法
    if(!isphonevalid(phone)){
        CustomMessageBox("警告","请输入合法的手机号！").exec();
        return ;
    }
    //与数据库中匹配
    bool loginSuccess;
    QString key=password.left(3);
    if(key!="@@@"){
        loginSuccess=loginuser(phone,password);
    }else{
        loginSuccess=loginstaff(phone,password);
    }
    if (loginSuccess) {
        if(key!="@@@"){
            QString sql="SELECT passenger_num FROM passenger_info WHERE phone = ?";
            QSqlQuery query(personaldb);
            query.prepare(sql);
            query.addBindValue(phone);
            if (query.exec() && query.next()) {
                passenger_num = query.value("passenger_num").toString();
                qDebug()<<"当前登录用户的passenger_num："<<passenger_num;
            } else {
                passenger_num="";
                qDebug()<<"查询 passenger_num 失败："<<query.lastError().text();
            }
            this->hide();
            qDebug() <<"login......";
            qDebug() <<"*****";
            hw->show();
        }
        else{
            QString sql="SELECT name FROM staff_info WHERE phone = ?";
            QSqlQuery query(personaldb);
            QString name;
            query.prepare(sql);
            query.addBindValue(phone);
            if (query.exec() && query.next()) {
                name= query.value("name").toString();
                qDebug()<<"当前登录管理员的name："<<passenger_num;
            } else {
                name="";
                qDebug()<<"查询 name 失败："<<query.lastError().text();
            }

            QString exeDir = QCoreApplication::applicationDirPath();
            QDir dir(exeDir);

            dir.cdUp();
            dir.cdUp();
            dir.cdUp();

            // 拼接管理程序路径
            QString exePath = dir.filePath("management/build/Desktop_Qt_6_9_3_MinGW_64_bit-Release/release/Management.exe");
            // QString exePath = "../Management/build/Desktop_Qt_6_9_3_MinGW_64_bit-Release/release/Management.exe";
            //传phone
            QProcess::startDetached(exePath);
            this->close();
            qDebug() <<"loginstaff......";
            qDebug() <<"*****";
        }
    } else {
        CustomMessageBox("警告","登录失败！手机号或密码错误！").exec();
        return ;
    }
}

//验证身份证号是否合法
bool LoginWidget::isidvalid(const QString& id){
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
bool LoginWidget::isphonevalid(const QString& phone){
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


//密码加密函数
QString LoginWidget::changepassword(const QString& password){
    QCryptographicHash hash(QCryptographicHash::Md5);
    hash.addData(password.toUtf8());
    return hash.result().toHex().toUpper();
}


//用户登录接口
bool LoginWidget::loginuser(const QString &phone, const QString &password){
    if(!db.isConnected()){
        qDebug() << "登录失败：请检查连接！";
        return false;
    }
    //查询密码
    QString sql = "SELECT password FROM `passenger_info` WHERE phone = ?";
    QSqlQuery query(personaldb);
    query.prepare(sql);
    query.addBindValue(phone);
    //查询是否成功
    if (!query.exec()){
        qDebug() << "登录失败：查询用户信息失败！错误信息：" << query.lastError().text();
        return false;
    }
    //该用户是否入库
    if(!query.next()){
        qDebug() << "该手机号"<<phone<<"未注册！" ;
        return false;
    }
    //核对密码
    QString dbpassword=query.value("password").toString();
    QString inputpassword=changepassword(password);
    //显示登录是否成功
    if(dbpassword==inputpassword){
        qDebug()<<"登录成功!";
    }else{
        qDebug()<<"登录失败：密码错误！";
    }
    return dbpassword==inputpassword;
}

//检查身份证号是否存在
bool LoginWidget::isid_exist(const QString& id){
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
bool LoginWidget::isphone_exist(const QString& phone){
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


//管理员登录接口
bool LoginWidget::loginstaff(const QString& phone,const QString& password){
    if(!db.isConnected()){
        qDebug() << "登录失败：请检查连接！";
        return false;
    }
    //查询密码
    QString sql = "SELECT password FROM `staff_info` WHERE phone = ?";
    QSqlQuery query(personaldb);
    query.prepare(sql);
    query.addBindValue(phone);
    //查询是否成功
    if (!query.exec()){
        qDebug() << "登录失败：查询用户信息失败！错误信息：" << query.lastError().text();
        return false;
    }
    //该用户是否入库
    if(!query.next()){
        qDebug() << "该手机号"<<phone<<"未注册！" ;
        return false;
    }
    //核对密码
    QString dbpassword=query.value("password").toString();
    QString inputpassword=changepassword(password);
    //显示登录是否成功
    if(dbpassword==inputpassword){
        qDebug()<<"登录成功!";
    }else{
        qDebug()<<"登录失败：密码错误！";
    }
    return dbpassword==inputpassword;
}



void LoginWidget::on_forgetpw_clicked()
{
    this->hide();
    qDebug() <<"register......";
    qDebug() <<"*****";
    rw->show();
    rw->showForgetPwPage();
}
