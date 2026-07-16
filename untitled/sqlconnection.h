#ifndef SQLCONNECTION_H
#define SQLCONNECTION_H

#include <QtSql/QSqlDatabase>
#include <QStringList>
#include <QtSql/QSqlQuery>
#include <QDebug>

class sqlconnection
{
    //数据库对象
    QSqlDatabase personaldb;
    //是否打开数据库
    bool openFlag;
public:
    //构造函数
    sqlconnection();
    //打开数据库
    void DBOpen();
    //关闭数据库
    void DBClose();
    //执行SQL查询
    QSqlQuery DBgetdata(QString sqlstr);
    //返回连接状态
    bool isConnected() const {
        return openFlag;
    }
    //得到数据库
    QSqlDatabase& getDB() {
        return personaldb;
    }
};

#endif // SQLCONNECTION_H
