#ifndef STFBLOCK_H
#define STFBLOCK_H

#include <QWidget>
#include <sqlconnection.h>

namespace Ui {
class StfblockWidget;
}

class StfblockWidget : public QWidget
{
    Q_OBJECT

public:
    explicit StfblockWidget(QWidget *parent = nullptr, sqlconnection& dbo = *new sqlconnection());
    ~StfblockWidget();

private:
    Ui::StfblockWidget *ui;

    sqlconnection& db;
    QSqlDatabase personaldb;

    int passenger_num;
    QString passenger_name;
    QString passenger_id;
    QString phone;

    int un_passenger_num;
    QString un_passenger_name;
    QString un_passenger_id;
    QString un_phone;

signals:
    void signalsBackToStaff(QWidget *parent=nullptr);
private slots:
    void on_Btn_back_clicked();
    void on_Btn_search_clicked();
    void on_Btn_pay_4_clicked();
    void on_Btn_pay_3_clicked();
    void on_Btn_pay_2_clicked();
    void on_Btn_pay_clicked();
    void on_Btn_search_2_clicked();
};

#endif // STFBLOCK_H
