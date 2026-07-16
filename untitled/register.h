#ifndef REGISTERWIDGET_H
#define REGISTERWIDGET_H

#include <QWidget>
#include <QString>
#include <QtSql/QSqlDatabase>
#include <QtSql/QSqlQuery>
#include <QDebug>
#include <QCryptographicHash>
#include <QtSql/QSqlError>
#include<QDate>

#include"sqlconnection.h"
namespace Ui {
class RegisterWidget;
}

class RegisterWidget : public QWidget
{
    Q_OBJECT

public:
    explicit RegisterWidget(QWidget *parent,sqlconnection& dbo);
    ~RegisterWidget();
    //用户注册接口
    bool registeruser(const QString &username, const QString &password, const QString &id,const QString& phone,quint8 age,const QString& sex);
    //管理员注册接口
    bool registerstaff(const QString& name,const QString& phone,const QString& password);
    //判断身份证号是否存在
    bool isid_exist(const QString &id);
    //判断手机号是否存在
    bool isphone_exist(const QString& phone);
    //身份证是否合法
    bool isidvalid(const QString& id);
    //手机号是否合法
    bool isphonevalid(const QString&phone);
    //跳转
    void showRegisterPage();
    void showForgetPwPage();
    //密码加密函数
    static QString changepassword(const QString &password);
signals:
    //跳转登录和注册
    void backToLogin();
private slots:
    void on_Btn_register_clicked();
    void on_confirm_clicked();

    void on_change_pw_clicked();

    void update_info();

private:
    Ui::RegisterWidget *ui;
    sqlconnection& db;
    QSqlDatabase personaldb;
    bool id_confirm=false;

};

#endif // REGISTERWIDGET_H
