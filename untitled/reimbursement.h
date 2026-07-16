#ifndef REIMBURSEMENT_H
#define REIMBURSEMENT_H

#include <QWidget>
#include <QObject>
#include <QPainter>
#include <QPrinter>
#include <QImage>
#include"sqlconnection.h"
#include"QButtonGroup"

namespace Ui {
class ReimbursementWidget;
}

class ReimbursementWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ReimbursementWidget(QWidget *parent,sqlconnection& dbo);
    ~ReimbursementWidget();
    //加载用户订单
    void load_userorder();
    //打印订单
    void generateFlightReceiptPDF();

private:
    Ui::ReimbursementWidget *ui;
    QButtonGroup *btnGroup;
    sqlconnection& db;
    QSqlDatabase personaldb;
    QString passenger_num;
    QString order_no;
    QString type="";
    bool isempty;
    void drawSectionTitle(QPainter &p,int x,int &y,int w,const QString &title);
    void drawTableRow(QPainter &p,int x,int &y,int colW,const QString &left1,const QString &right1,const QString &left2,const QString &right2);

signals:
    void signalBackToHome(QWidget *parent=nullptr);
private slots:

    void on_Btn_back_clicked();
    void on_Btn_sure_clicked();
    void updateFormType(int type);
};

#endif // REIMBURSEMENT_H
