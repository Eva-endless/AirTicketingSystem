#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->sw=new StaffWidget(nullptr);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_Btn_start_clicked()
{
    this->close();
    qDebug()<<"Staff";
    qDebug()<<"*****";
    sw->show();
}

