#include "connectionmanager.h"
#include "config.h"

ConnectionManager* ConnectionManager::instance = nullptr;

ConnectionManager* ConnectionManager::getInstance() {
    if (!instance) {
        instance = new ConnectionManager();
    }
    return instance;
}

ConnectionManager::ConnectionManager(QObject *parent) 
    : QObject(parent)
{
    socket = new QTcpSocket(this);
    connect(socket, &QTcpSocket::connected, this, [](){ 
        qDebug() << "成功连接到服务器"; 
    });
    connect(socket, QOverload<QAbstractSocket::SocketError>::of(&QAbstractSocket::errorOccurred),
        [this](QAbstractSocket::SocketError error){
            qWarning() << "连接错误:" << socket->errorString();
        });
}

void ConnectionManager::connectToHost()
{
    if(socket->state() != QAbstractSocket::ConnectedState) {
        socket->connectToHost(SERVER_IP, SERVER_PORT.toUShort());
    }
}

QTcpSocket* ConnectionManager::getSocket()
{
    if(socket->state() != QAbstractSocket::ConnectedState) {
        connectToHost();
    }
    return socket;
}
