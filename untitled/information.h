#ifndef INFORMATION_H
#define INFORMATION_H

#include <QWidget>
#include <QSqlDatabase>
#include"sqlconnection.h"

namespace Ui {
class InformationWidget;
}

class InformationWidget : public QWidget
{
    Q_OBJECT

public:
    explicit InformationWidget(QWidget *parent,sqlconnection& dbo);
    ~InformationWidget();

private:
    Ui::InformationWidget *ui;
    bool isLineEditVisible=false;
    sqlconnection& db;
    QSqlDatabase personaldb;
    QString num;
    void showname();
    void showpicture();
    QPixmap makeround(const QPixmap &src);

signals:
    void signalBackToHome(QWidget *parent=nullptr);

private slots:
    void on_Btn_back_clicked();
    void on_Btn_change_clicked();
    void on_Btn_sure_2_clicked();
    void on_Btn_sure_clicked();
    void on_Btn_sure_3_clicked();
};

#endif // INFORMATION_H
