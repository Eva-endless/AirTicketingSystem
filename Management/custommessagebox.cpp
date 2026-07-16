#include "custommessagebox.h"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGraphicsBlurEffect>

CustomMessageBox::CustomMessageBox(const QString &title,const QString &text,bool yes,QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(title);

    // 透明、去掉边框
    setAttribute(Qt::WA_TranslucentBackground);
    setWindowFlags(Qt::FramelessWindowHint | Qt::Dialog);
    //大小（嘶，后面要改估计
    setFixedSize(280, 150);

    // 毛玻璃
    QWidget *bg = new QWidget(this);
    bg->setObjectName("bg");
    bg->setGeometry(rect());
    bg->setStyleSheet("background: rgba(255,255,255,180); border-radius:18px;");

    QGraphicsBlurEffect *blur = new QGraphicsBlurEffect(this);
    //模糊度
    blur->setBlurRadius(25);
    bg->setGraphicsEffect(blur);

    //文字、按钮
    QWidget *content = new QWidget(this);
    content->setGeometry(rect());
    content->setAttribute(Qt::WA_TransparentForMouseEvents, false);
    content->setStyleSheet("background: transparent;");

    QLabel *lab = new QLabel(text, content);
    lab->setWordWrap(true);
    lab->setAlignment(Qt::AlignCenter);
    lab->setStyleSheet("font-size:18px; color:rgb(128, 98, 126);");

    QString yestext;
    QString notext;
    if(yes){
        yestext="确认";
        notext="取消";
    }else{
        yestext="好的";
    }
    QPushButton *btn = new QPushButton(yestext, content);
    btn->setFixedSize(100, 36);
    btn->setStyleSheet(
        "background-color:rgb(208, 162, 205);"
        "border-radius:18px;"
        "color:white; font-size:15px;"
        );
    btn->setCursor(Qt::PointingHandCursor);
    connect(btn, &QPushButton::clicked, this, &QDialog::accept);

    //布局
    QVBoxLayout *v = new QVBoxLayout(content);
    v->addWidget(lab);
    v->addStretch();

    QHBoxLayout *h = new QHBoxLayout;
    h->addStretch();
    h->addWidget(btn);
    if(yes){
        QPushButton *btn2 = new QPushButton(notext, content);
        btn2->setFixedSize(100, 36);
        btn2->setStyleSheet(
            "background-color:rgb(208, 162, 205);"
            "border-radius:18px;"
            "color:white; font-size:15px;"
            );
        btn2->setCursor(Qt::PointingHandCursor);
        connect(btn2, &QPushButton::clicked, this, &QDialog::reject);
        h->addWidget(btn2);
    }

    v->addLayout(h);
    v->setContentsMargins(20, 20, 20, 20);
}
