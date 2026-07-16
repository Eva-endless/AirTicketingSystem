#ifndef HOME_H
#define HOME_H

#include <QWidget>

#include"book.h"
#include"information.h"
#include"management.h"
#include"reimbursement.h"
#include"seat.h"
#include"sqlconnection.h"
#include"show.h"
#include "audiohelper.h"
namespace Ui {
class HomeWidget;
}

class HomeWidget : public QWidget
{
    Q_OBJECT


protected:
    void showEvent(QShowEvent *event) override{
        AudioHelper::getInstance()->stopBgm();
        QWidget::showEvent(event);
    }

    void hideEvent(QHideEvent *event) override {
        AudioHelper::getInstance()->playBgm(); // 隐藏home时播放
        QWidget::hideEvent(event);
    }

public:
    explicit HomeWidget(QWidget *parent, sqlconnection& dbo);
    ~HomeWidget();
    void isFinished();

private slots:
    void on_Btn_book_clicked();

    void on_Btn_info_clicked();

    void on_Btn_order_clicked();

    void on_Btn_reim_clicked();

    void on_Btn_seat_clicked();

private:
    Ui::HomeWidget *ui;
    BookWidget *bw;
    InformationWidget *iw;
    ManagementWidget *mw;
    ReimbursementWidget *rw;
    SeatWidget *seatw;
    ShowWidget* sw;
    sqlconnection& db;
    QSqlDatabase personaldb;
};

#endif // HOME_H
