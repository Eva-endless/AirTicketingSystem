#ifndef SHOW_H
#define SHOW_H

#include <QWidget>
#include <QScrollBar>
#include <QTableWidget>
#include <QDate>

#include"pay.h"
#include"sqlconnection.h"

namespace Ui {
class ShowWidget;
}

class ShowWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ShowWidget(QWidget* parent,const QList<QVector<QVariant>>& mygo,const QList<QVector<QVariant>>& myback, sqlconnection& dbo, bool isChangeTicket=false);
    ~ShowWidget();
    void onReceiveChange(const QString& city_from, const QString& city_to, const QDate& startDate, const QDate& endDate, QString selected_order_num);

private slots:
    void on_Btn_back_clicked();


    void on_Btn_pay_clicked();

    void gotoFirstPage();
    void gotoNextPage();

private:
    Ui::ShowWidget *ui;
    PayWidget *pw;
    void initTableStyle(QTableWidget* table);
    QList<QVector<QVariant>> go;
    QList<QVector<QVariant>> back;
    void showdata(QTableWidget* table,const QList<QVector<QVariant>>& go, bool showEmptyTip = true);
    sqlconnection& db;
    QSqlDatabase personaldb;
    bool isChangeTicket;
    QString originalOrderNo;
    void queryChangeFlight(const QString& city_from, const QString& city_to, const QDate& startDate, const QDate& endDate);
signals:
    void signalBackToBook(QWidget *parent=nullptr);
    void signalBackToManagement(QWidget *parent=nullptr);
    void signalBackToShow(QWidget *parent=nullptr);
};

QString changedate(const QString& time);
QString isbeyond(const QString& time_begin,const QString& time_end);

#endif // SHOW_H
