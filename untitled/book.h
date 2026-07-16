#ifndef BOOK_H
#define BOOK_H

#include <QWidget>
#include <QSqlDatabase>
#include <QDate>
#include <QTimer>
#include<QButtonGroup>
#include"show.h"
#include"sqlconnection.h"

namespace Ui {
class BookWidget;
}

class BookWidget : public QWidget
{
    Q_OBJECT

public:
    explicit BookWidget(QWidget *parent,sqlconnection& dbo);
    ~BookWidget();

private:
    Ui::BookWidget *ui;
    ShowWidget *sw;
    QButtonGroup *tripGroup;
    sqlconnection& db;
    QSqlDatabase personaldb;

private slots:
    void updateFormByTripType(int type);
    void on_Btn_back_clicked();
    void on_Btn_search_clicked();
    QList<QVector<QVariant>> search(const QString flight_id,const QString city_from,const QString city_to,const QDate time_go);

signals:
    void signalBackToHome(QWidget *parent=nullptr);
};

#endif // BOOK_H
