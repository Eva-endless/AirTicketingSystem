#ifndef CUSTOMMESSAGEBOX_H
#define CUSTOMMESSAGEBOX_H
#include <QDialog>
class CustomMessageBox :public QDialog {
    Q_OBJECT
public:
    explicit CustomMessageBox(const QString &title,const QString &text,bool yes=false,QWidget *parent = nullptr);
};

#endif // CUSTOMMESSAGEBOX_H
