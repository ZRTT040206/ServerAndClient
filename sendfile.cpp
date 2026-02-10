#include "sendfile.h"
#include "QDebug"
#include "QThread"
#include "QTcpServer"
#include "QHostAddress"
SendFile::SendFile(QObject *parent)
    : QObject{parent}
{}

void SendFile::connectServer(unsigned short port, QString ip)
{
    //连接服务器
    m_tcp = new QTcpSocket;
    m_tcp->connectToHost(QHostAddress(ip),port);//连接成功会发送信号
    connect(m_tcp,&QTcpSocket::connected,this,&SendFile::connectOK);
    connect(m_tcp,&QTcpSocket::disconnected,this,[=](){
        m_tcp->close();
        deleteLater();
        emit gameover();
    });
}

void SendFile::sendFile(QString path)
{
    if(m_tcp->waitForConnected())
    {
        m_tcp->write(path.toUtf8());  // 将 QString 转换为字节流发送
        m_tcp->flush();  // 确保数据立即发送

        // 等待发送完毕
        m_tcp->waitForBytesWritten();
    }
}
