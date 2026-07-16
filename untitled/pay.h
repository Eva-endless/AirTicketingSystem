#ifndef PAY_H
#define PAY_H

#include <QWidget>
#include <QSqlQueryModel>
#include "sqlconnection.h"

namespace Ui {
class PayWidget;
}

class PayWidget : public QWidget
{
    Q_OBJECT

public:
    explicit PayWidget(sqlconnection& dbo, QString go_no, QString back_no, bool isChangeTicket, QString originalOrderNo, QWidget *parent = nullptr);
    bool isidvalid(const QString& id);
    ~PayWidget();
    bool isDuplicateTicket(const QString& flightNo, const QString& passengerId);
    bool isDuplicateFavourite(const QString& passengerNum, const QString& flightNo, const QString& passengerId);
    bool updateFlightTicketCount(const QString& flightNo, const QString& seatType, int changeAmount);

private:
    Ui::PayWidget *ui;
    QSqlQueryModel* select_model;
    QSqlQueryModel* add_model;

    sqlconnection& db;
    QSqlDatabase personaldb;

    QString selectedName;
    QString selectedId;

    QString go_no;
    QString back_no;
    bool isBack = false;

    QString selectedSeatType;

    bool isChangeTicket;
    QString originalOrderNo;
    QString originalPassengerName;
    QString originalPassengerId;

    double cancel_price_go;
    double cancel_price_back;

signals:
    void signalBackToShow(QWidget *parent=nullptr);
private slots:
    void on_Btn_back_clicked();
    void on_Btn_select_clicked();
    void on_Btn_add_clicked();
    void on_enter_btn_2_clicked();
    void on_pay_btn_1_clicked();
    void on_pay_btn_3_clicked();
    void on_favourite_btn_1_clicked();
    void on_enter_btn_3_clicked();
    void on_delete_btn_clicked();
};

#endif // PAY_H
