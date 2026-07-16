#ifndef LOGIN_H
#define LOGIN_H

#include <QWidget>
#include <QString>
#include <QtSql/QSqlDatabase>
#include <QtSql/QSqlQuery>
#include <QDebug>
#include <QCryptographicHash>
#include <QtSql/QSqlError>
#include<QDate>



#include"register.h"
#include"home.h"
#include"sqlconnection.h"

namespace Ui {
class LoginWidget;
}

class LoginWidget : public QWidget
{
    Q_OBJECT

public:
    explicit LoginWidget(QWidget *parent,sqlconnection& dbo);
    ~LoginWidget();
    //用户登录接口
    bool loginuser(const QString &phone, const QString &password);
    //管理员登录接口
    bool loginstaff(const QString& phone,const QString& password);
    //判断身份证号是否存在
    bool isid_exist(const QString &id);
    //判断手机号是否存在
    bool isphone_exist(const QString& phone);
    //
    static QString getNum(){
        return passenger_num;
    }
private slots:
    void on_Btn_loginregister_clicked();

    void on_Btn_login_clicked();

    void on_forgetpw_clicked();

private:
    Ui::LoginWidget *ui;
    RegisterWidget *rw;
    HomeWidget *hw;
    sqlconnection& db;
    QSqlDatabase personaldb;
    static QString passenger_num;
    //密码加密函数
    QString changepassword(const QString &password);
    //身份证是否合法
    bool isidvalid(const QString& id);
    //手机号是否合法
    bool isphonevalid(const QString&phone);
};

#endif // LOGIN_H
