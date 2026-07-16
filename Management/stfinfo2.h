#ifndef STFINFO2_H
#define STFINFO2_H

#include <QWidget>
#include <QDateTime>
#include"sqlconnection.h"

namespace Ui {
class Stfinfo2Widget;
}

class Stfinfo2Widget : public QWidget
{
    Q_OBJECT

public:
    explicit Stfinfo2Widget(QWidget *parent = nullptr, sqlconnection& = *new sqlconnection());
    ~Stfinfo2Widget();

    void setSelectedOrder(const QString& order_num, const QString& flight_num);
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    Ui::Stfinfo2Widget *ui;
    sqlconnection& db;
    QSqlDatabase personaldb;

    QString order_num;
    QString flight_num;
    QString fpassenger_name;
    QString fpassenger_id;
    bool ispaid;
    bool isfinished;
    bool iscancel;
    QString isTrans;
    QString airport_trans;
    QDateTime trans_begin;
    QDateTime trans_end;
    QDateTime time_begin;
    QDateTime time_end;
    QString city_from;
    QString city_to;
    QString airport_from;
    QString airport_to;
    QString seat_type;
    QString company;
    QString price;
    QString seat_no;
    double cancel_price;

signals:
    void signalsBackToStfinfo(QWidget *parent=nullptr);
    void signalsBackToStfinfoWithIndex(int idx);
private slots:
    void on_Btn_back_clicked();
    void on_Btn_start_clicked();
    void on_Btn_start_2_clicked();
};

#endif // STFINFO2_H
