#include "sqlconnection.h"

//构造函数
sqlconnection::sqlconnection() {
    openFlag=false;
}

//打开数据库
void sqlconnection::DBOpen(){
    if(!openFlag){
        personaldb = QSqlDatabase::addDatabase("QODBC");
        personaldb.setHostName("127.0.0.1");
        personaldb.setPort(3306);
        personaldb.setDatabaseName("personaldb");     // ODBC 数据源名称
        bool ok=personaldb.open();
        if(!ok)
            qDebug()<<"失败,personaldb数据库文件打开失败！";
        else
        {   qDebug()<<"成功,personaldb数据库文件打开成功！";
            openFlag = true;
        }
    }
}

//关闭数据库
void sqlconnection::DBClose(){
    openFlag = false;
    personaldb.close();
}

//执行SQL查询
QSqlQuery sqlconnection::DBgetdata(QString sqlstr){
    QSqlQuery query = QSqlQuery(personaldb);
    query.exec(sqlstr);
    return query;
}


