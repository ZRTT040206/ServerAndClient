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
    ui->ConnectMessage->setText("未连接");

    ui->ConnectServer->setEnabled(true);
    ui->pushButton_3->setEnabled(false);
    //创建子对象
    t  = new QThread;
    //创建任务对象
    worker = new SendFile;

    worker->moveToThread(t);//将worker这个类移动到线程t中,此时worker中的函数运行便在子线程中，与主线程运行不排斥
    connect(this,&MainWindow::startConnect,worker,&SendFile::connectServer);
    connect(this,&MainWindow::disConnect,worker,&SendFile::disConnectServer);
    connect(this,&MainWindow::startsend,worker,&SendFile::sendFile);
    connect(worker,&SendFile::connectOK,this,[=](){
        QMessageBox::information(this, "Connection Status", "The connection was successful.");
        QString s = "连接到了ip:";
        s+=ui->IP->toPlainText();
        ui->ConnectMessage->setText(s);
        ui->ConnectServer->setEnabled(false);
        ui->pushButton_3->setEnabled(true);
    });
    connect(worker,&SendFile::gameover,this,[=](){
        QMessageBox::information(this, "Connection Status", "The Disconnection was successful.");
        ui->ConnectMessage->setText("未连接");
        ui->ConnectServer->setEnabled(true);
        ui->pushButton_3->setEnabled(false);
    });
    connect(worker,&SendFile::connectFalse,this,[=](){
        QMessageBox::information(this, "Connection Status", "Connect faild,please check the IP address or port.");
    });
    //connect(t, &QThread::finished,worker, &QObject::deleteLater);
    t->start();
}

MainWindow::~MainWindow()
{
    t->quit();
    t->wait();//等待退出完成
    delete worker;
    delete t;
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


void MainWindow::on_pushButton_3_clicked()
{
    emit disConnect();
}

