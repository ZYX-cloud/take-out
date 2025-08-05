#ifndef CONNECTIONMANAGER_H
#define CONNECTIONMANAGER_H

#include <QObject>
#include <QTcpSocket>

class ConnectionManager : public QObject
{
    Q_OBJECT
    
private:
    explicit ConnectionManager(QObject *parent = nullptr);
    static ConnectionManager *instance;
    QTcpSocket *socket;

public:
    static ConnectionManager* getInstance();
    QTcpSocket* getSocket();
    void connectToHost();
};

#endif // CONNECTIONMANAGER_H
