#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "sendfile.h"
#include "QThread"
QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
signals:
    void startConnect(unsigned short,QString);
    void startsend(QString);
    void disConnect();
private slots:
    void on_ConnectServer_clicked();

    void on_pushButton_clicked();

    void on_pushButton_3_clicked();

private:
    QThread *t;
    SendFile * worker;
private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
