#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <Qthread>
#include "sendfile.h"
#include "QMessageBox"
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->IP->setText("127.0.0.1");
    ui->Port->setText("9999");
    ui->progressBar->setRange(0,100);
    ui->progressBar->setValue(0);

    //创建子对象
    QThread *t  = new QThread;
    //创建任务对象
    SendFile * worker = new SendFile;

    worker->moveToThread(t);//将worker这个类移动到线程t中,此时worker中的函数运行便在子线程中，与主线程运行不排斥
    connect(this,&MainWindow::startConnect,worker,&SendFile::connectServer);
    connect(this,&MainWindow::startsend,worker,&SendFile::sendFile);
    connect(worker,&SendFile::connectOK,this,[=](){
        QMessageBox::information(this, "Connection Status", "The connection was successful.");
        QString s = "连接到了ip:";
        s+=ui->IP->toPlainText();
        ui->ConnectMessage->setText(s);
    });
    connect(worker,&SendFile::gameover,this,[=](){
        t->quit();
        t->wait();//等待退出完成
        worker->deleteLater();
        t->deleteLater();
        ui->ConnectMessage->setText("未连接");
    });
    t->start();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_ConnectServer_clicked()
{
    QString IP =ui->IP->toPlainText();
    unsigned short Port=ui->Port->toPlainText().toShort();
    emit startConnect(Port,IP);

}


void MainWindow::on_pushButton_clicked()
{
    QString mess = ui->lineEdit->text();
    ui->lineEdit->clear();
    emit startsend(mess);
}

