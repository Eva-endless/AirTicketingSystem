#ifndef MANAGEMENT_H
#define MANAGEMENT_H

#include <QWidget>
#include <QShowEvent>
#include <QSqlQueryModel>
#include "sqlconnection.h"
#include "show.h"
#include <QDate>
#include<QButtonGroup>
namespace Ui {
class ManagementWidget;
}

class ManagementWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ManagementWidget(QWidget *parent = nullptr, sqlconnection& dbo = *new sqlconnection(), ShowWidget* showWidget = nullptr);
    ~ManagementWidget();
    void loadSchedulePage();
    void setchangedate();
    void setpage();

protected :
    void showEvent(QShowEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;
private slots:
    void on_Btn_back_clicked();

    void on_Btn_mytour_3_clicked();

    void on_Btn_mytour_4_clicked();

    void on_Btn_mytour_clicked();

    void on_Btn_mytour_2_clicked();

    void on_Btn_loginregister_clicked();

    void updateFormChoice(int type);

    void on_schedule_tb_doubleClicked(const QModelIndex &index);

signals:
    void signalBackToHome(QWidget *parent=nullptr);
    void signalChange(const QString& city_from, const QString& city_to, const QDate& startDate, const QDate& endDate, QString selected_order_num);

private:
    Ui::ManagementWidget *ui;
    QButtonGroup *choiceGroup;
    QSqlQueryModel *schedule_model;
    QSqlQueryModel *favourite_model;
    QSqlQueryModel *cancel_model;
    QSqlQueryModel *change_model;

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
    QString city_trans;
    QDateTime trans_begin;
    QDateTime trans_end;
    QDateTime time_begin;
    QDateTime time_end;
    QString city_from;
    QString city_to;
    QString seat_type;
    QString company;
    QString airport_from;
    QString airport_to;
    QString airport_trans;
    bool visible=false;

    QString selected_order_num;

    ShowWidget* m_showWidget;

    double cancel_price;

};

#endif // MANAGEMENT_H
