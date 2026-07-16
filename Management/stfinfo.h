#ifndef STFINFO_H
#define STFINFO_H

#include <QWidget>
#include"stfinfo2.h"
#include"sqlconnection.h"
#include <QSqlQueryModel>

namespace Ui {
class StfinfoWidget;
}

class StfinfoWidget : public QWidget
{
    Q_OBJECT

public:
    explicit StfinfoWidget(QWidget *parent = nullptr, sqlconnection& dbo = *new sqlconnection());
    ~StfinfoWidget();
    void setFlight(const QString& flight_num);
    bool updateFlightTicketCount(const QString& flightNo, const QString& seatType, int changeAmount);
    bool isDuplicateTicket(const QString& flightNo, const QString& passengerId);

private:
    Ui::StfinfoWidget *ui;
    Stfinfo2Widget *stfin2w;

    sqlconnection& db;
    QSqlDatabase personaldb;

    QSqlQueryModel *info_model;

    QString search_text;
    QDateTime search_date;
    int passenger_num;
    QString passenger_name;
    QString order_num;
    QString flight_num;
    QString flight_num_change;
    double Price;
    QString selectedSeatType;
    QString selectedName;
    QString selectedId;
    double cancel_price_go;
    bool isChangeTicket;
    double economyPrice;
    double businessPrice;
    double totalAirportFuel;

    QString city_from;
    QString city_to;

signals:
    void signalsBackToStaff(QWidget*parent=nullptr);

private slots:
    void on_Btn_back_clicked();
    void on_Btn_search_clicked();
    void on_Btn_change_clicked();
    void handleBackToStfinfoWithIndex(int idx);
    void on_Btn_search_2_clicked();
};

#endif // STFINFO_H
