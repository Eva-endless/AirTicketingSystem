#ifndef SEAT_H
#define SEAT_H

#include <QWidget>
#include"QPushButton"
#include"sqlconnection.h"

namespace Ui {
class SeatWidget;
}

class SeatWidget : public QWidget
{
    Q_OBJECT

public:
    explicit SeatWidget(QWidget *parent,sqlconnection& dbo);
    ~SeatWidget();
    //加载用户订单
    void load_userorder();
    //点击按钮
    void select_seat(QPushButton* btn);
    //设置不可用按钮
    void set_useless();
private:
    Ui::SeatWidget *ui;
    sqlconnection& db;
    QSqlDatabase pearsonaldb;
    QString passenger_num;
    QList<QPushButton*> sw_seats;
    QList<QPushButton*> jj_seats;
    QString curr_flight_no;
    QString curr_seat_type;
    QString curr_size;
    QString curr_order;
    QString selected_seat="";
    void initseat();
    int toindex(QChar c);

signals:
    void signalBackToHome(QWidget *parent=nullptr);
private slots:
    void on_Btn_back_clicked();
    void on_comboBox_currentIndexChanged(int index);
    void on_Btn_loginregister_clicked();
    void on_spinBox_3_valueChanged(int arg1);
    void on_spinBox_4_valueChanged(int arg1);
};

#endif // SEAT_H
