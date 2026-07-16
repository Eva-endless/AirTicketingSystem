#ifndef STFMODI_H
#define STFMODI_H

#include <QWidget>
#include<QButtonGroup>
#include<QCloseEvent>
#include"sqlconnection.h"
namespace Ui {
class StfmodiWidget;
}

class StfmodiWidget : public QWidget
{
    Q_OBJECT

public:
    explicit StfmodiWidget(QWidget *parent,sqlconnection& dbo);
    ~StfmodiWidget();

private:
    Ui::StfmodiWidget *ui;
    QButtonGroup *btnGroup;
    sqlconnection& db;
    QSqlDatabase personaldb;
    void search(const QString flight_id,const QString city_from,const QString city_to,const QDate time_go,int index);

signals:
    void signalsBackToStaff(QWidget *parent=nullptr);

private slots:
    void updateFormByType(int type);
    void closeEvent(QCloseEvent *event);
    void on_Btn_back_clicked();
    void on_Btn_addFlight_clicked();
    void on_Btn_add_2_clicked();
    void on_Btn_delete_2_clicked();
    void on_Btn_search_5_clicked();
    void on_Btn_delay_2_clicked();
};

#endif // STFMODI_H
