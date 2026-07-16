#ifndef STAFF_H
#define STAFF_H

#include <QWidget>
#include"stfinfo.h"
#include"stfblock.h"
#include"stfmodi.h"
#include"sqlconnection.h"
namespace Ui {
class StaffWidget;
}

class StaffWidget : public QWidget
{
    Q_OBJECT

public:
    explicit StaffWidget(QWidget *parent,sqlconnection& dbo);
    ~StaffWidget();

private slots:
    void on_Btn_userinfo_clicked();

    void on_Btn_blocked_clicked();

    void on_Btn_modi_clicked();

    void on_pushButton_clicked();

private:
    Ui::StaffWidget *ui;
    StfinfoWidget *stfinw;
    StfblockWidget *stfblow;
    StfmodiWidget *stfmodiw;
    sqlconnection& db;
};

#endif // STAFF_H
