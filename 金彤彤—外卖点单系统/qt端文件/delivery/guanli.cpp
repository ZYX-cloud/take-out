#include "guanli.h"
#include "ui_guanli.h"

guanli::guanli(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::guanli)
{
    ui->setupUi(this);
    /**************设置组件内容**************/
    //设置窗口标题
    this->setWindowTitle("管理员");
    //QPushbutton:用户注册、骑手注册、商家注册
    this->users_recv = new QPushButton("用户信息显示",this);
    users_recv->resize(100,30);
    users_recv->move(30,100);
    //QTableWidget：菜品展示表单
    this->show_users = new QTableWidget(10,3);
    show_users->resize(450,300);
    show_users->setHorizontalHeaderLabels(QStringList() << "昵称" << "账户" << "密码" );
    /**************通信部分连接*******************/
    connect(this->users_recv, &QPushButton::clicked, this, &guanli::users_recv_clicked);
    //用于客户端的
    client = new QTcpSocket(this);
    connect(client, &QTcpSocket::connected, this, &guanli::connect_slot);
    connect(client, &QTcpSocket::readyRead, this, &guanli::readyRead_slot);
    connect(client, &QTcpSocket::disconnected, this, &guanli::disconnected_slot);

}

guanli::~guanli()
{
    delete ui;
}
//界面跳转函数
void guanli::jump_guanli()
{
    this->show();
    //连接
    QString ip = "192.168.0.128";        //ip
    QString port1 = "9999";
    quint16 port = port1.toUInt();   //端口号
    //调用套接字成员函数连接服务器
    qDebug()<<"开始连接！";
    client->connectToHost(ip,port);
}
//获取所有用户信息槽函数
void guanli::users_recv_clicked()
{
    //向服务器端发送数字13，事件13（获取所有用户信息事件）发生
    QString msg = "13";
    //发送消息
    client->write(msg.toLocal8Bit());
    //从套接字中读取数据并转换成Qstring格式
    client->waitForReadyRead();
    QByteArray msg_recv = client->readAll();
    QString recv2 = QString::fromUtf8(msg_recv);
    int k = recv2.toUInt();
    qDebug()<<"传来数据为："<<k;
    //接收到所有的用户信息,写入下方表格
    //写入内容用的一会连接到按钮get_menu
    for (int row = 0; row < k; ++row) {
        //接收到所有信息,写入下方表格
        client->waitForReadyRead();
        QByteArray msg_recv1 = client->readAll();
        QString recv1 = QString::fromUtf8(msg_recv1);
        qDebug()<<"接收到信息："<<recv1;
        QTableWidgetItem *item1 = new QTableWidgetItem(recv1);
        show_users->setItem(row,0,item1);

        client->waitForReadyRead();
        QByteArray msg_recv2 = client->readAll();
        QString recv2 = QString::fromUtf8(msg_recv2);
        qDebug()<<"接收到信息："<<recv2;
        QTableWidgetItem *item2 = new QTableWidgetItem(recv2);
        show_users->setItem(row,1,item2);

        client->waitForReadyRead();
        QByteArray msg_recv3 = client->readAll();
        QString recv3 = QString::fromUtf8(msg_recv3);
        qDebug()<<"接收到信息："<<recv3;
        QTableWidgetItem *item3 = new QTableWidgetItem(recv3);
        show_users->setItem(row,2,item3);
    }
    //从数据库接收数据
    show_users->show();

}
//连接
void guanli::connect_slot()
{
    qDebug()<<"管理员界面与服务器连接";
    //QMessageBox::information(this,"提示","成功与服务器连接");
}
//断开连接
void guanli::disconnected_slot()
{
    qDebug()<<"注册完毕，与服务器断开连接";
    //QMessageBox::information(this,"提示","成功与服务器断开连接");
    this->close();
}
//读取数据
void guanli::readyRead_slot()
{

}
