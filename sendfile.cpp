#include "sendfile.h"
#include "QDebug"
#include "QThread"
#include "QTcpServer"
#include "QHostAddress"
SendFile::SendFile(QObject *parent)
    : QObject{parent}
{
    m_tcp = new QTcpSocket;
    connect(m_tcp,&QTcpSocket::connected,this,&SendFile::connectOK);
    connect(m_tcp, &QTcpSocket::disconnected, this, [=](){
        m_tcp->deleteLater();   // 安全释放 socket
        m_tcp = nullptr;
        emit gameover();
    });
}

void SendFile::connectServer(unsigned short port, QString ip)
{
    //连接服务器
    if(!m_tcp) {
        // 如果 socket 被删除了，重新创建
        m_tcp = new QTcpSocket();

        connect(m_tcp, &QTcpSocket::connected, this, &SendFile::connectOK);
        connect(m_tcp, &QTcpSocket::disconnected, this, [=]() {
            m_tcp->deleteLater();
            m_tcp = nullptr;
            emit gameover();
        });
    }
    if(m_tcp->state() == QAbstractSocket::UnconnectedState)
        m_tcp->connectToHost(QHostAddress(ip), port);
    else emit connectFalse();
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

void SendFile::disConnectServer()
{
    if(m_tcp && m_tcp->state() != QAbstractSocket::UnconnectedState)
    {
        m_tcp->disconnectFromHost(); // 异步断开
        // 等待 disconnected 信号触发 gameover
    }
}
