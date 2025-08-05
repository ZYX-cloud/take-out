#include "usercil.h"
#include "ui_usercil.h"

usercil::usercil(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::usercil)
{
    ui->setupUi(this);
    this->resize(400,400);
    /**************设置组件内容**************/
    //设置窗口标题
    this->setWindowTitle("用户客户端");

    //QPushbutton:获取商家，进入点餐页面
    this->get_trader = new QPushButton("获取商家",this);
    get_trader->resize(100,30);
    get_trader->move(30,30);

    this->choose_trader = new QPushButton("进入点餐界面",this);
    choose_trader->resize(200,30);
    choose_trader->move(this->get_trader->x(),this->get_trader->y()+150);

    //QLabel：商家名
    this->name_trader = new QLabel(this);
    name_trader->resize(30,30);
    name_trader->move(this->choose_trader->x(),this->get_trader->y()+80);
    name_trader->setText("商家名：");
    name_trader->setScaledContents(true);
    this->name_usercil = new QLabel(this);
    name_usercil->move(140,370);
    name_usercil->resize(300,30);
    name_usercil->setText("亲爱的，***用户，欢迎使用您的主页");

    //QLineEdit：商家名文本
    this->name_trader_text = new QLineEdit(this);
    name_trader_text->resize(250,30);
    name_trader_text->move(this->choose_trader->x()+60,this->get_trader->y()+80);

    //QTableWidget：商家展示表单
    this->show_trader = new QTableWidget(10,2);
    show_trader->resize(300,300);
    show_trader->move(this->get_trader->x(),this->get_trader->y()+50);
    show_trader->setHorizontalHeaderLabels(QStringList() << "序号" << "商店名" );
    /********************连接************************/
    connect(this->get_trader, &QPushButton::clicked, this, &usercil::get_trader_clicked);
    connect(this->choose_trader, &QPushButton::clicked, this, &usercil::choose_trader_clicked);
    //把跳转信号的按键槽函数连接到对应的界面槽函数
    o = new order;
    connect(this,&usercil::jump_order,o,&order::jump_order);
    /**************通信部分连接*******************/
    //用于客户端的
    client = new QTcpSocket(this);
    connect(client, &QTcpSocket::connected, this, &usercil::connect_slot);
    connect(client, &QTcpSocket::readyRead, this, &usercil::readyRead_slot);
    connect(client, &QTcpSocket::disconnected, this, &usercil::disconnected_slot);



}

usercil::~usercil()
{
    delete ui;
}
//界面跳转槽函数
// void usercil::jump_usercil()
// {
//     this->show();
//     //连接
//     QString ip = SERVER_IP;        //ip
//     QString port1 = SERVER_PORT;
//     quint16 port = port1.toUInt();   //端口号
//     //调用套接字成员函数连接服务器
//     qDebug()<<"开始连接！";
//     client->connectToHost(ip,port);
// }

void usercil::jump_usercil() {
    this->show();
    // 替换原有连接代码
    client = ConnectionManager::getInstance()->getSocket();
    qDebug()<<"开始连接！";
    connect(client, &QTcpSocket::readyRead, this, &usercil::readyRead_slot);
}

//显示所有商铺按键
void usercil::get_trader_clicked()
{
    //向服务器端发送数字3，事件3（获取所有商铺）发送
    //组织要发送的消息
    QString msg = "3";
    //发送消息
    client->write(msg.toLocal8Bit());
    //接收到所有的商铺信息,写入下方表格
    client->waitForReadyRead();
    QByteArray msg_recv = client->readAll();
    QString recv = QString::fromUtf8(msg_recv);
    qDebug()<<"接收到了！"<<recv;
    int k = recv.toUInt();
    qDebug()<<k;
    //写入内容用的一会连接到按钮get_trader
    for (int row = 0; row < k; ++row) {
        client->waitForReadyRead();
        //接收到所有的商铺信息,写入下方表格
        QByteArray msg_recv = client->readAll();
        QString recv = QString::fromUtf8(msg_recv);
        qDebug()<<"接收到信息："<<recv;
        int n=row+1;
        QString str = QString::number(n);
        QTableWidgetItem *num = new QTableWidgetItem(str);
        QTableWidgetItem *item = new QTableWidgetItem(recv);
        show_trader->setItem(row,0,num);
        show_trader->setItem(row,1,item);
    }
     show_trader->show();
}
//跳转点菜界面按键
void usercil::choose_trader_clicked()
{
    //1、判断商铺名是否为空
    if(name_trader_text->text().isEmpty())
    {
        QMessageBox::information(this,"提示","请输入要进行点餐的商铺名");
    }else
    {
        //追加功能：应该有一个事件12，用于判断该商铺是否存在
        //向服务器端发送数字12，事件12（查找商铺）发送
        //组织要发送的消息
        QString msg = "12";
        //发送消息
        client->write(msg.toLocal8Bit());
        client->waitForReadyRead();
        QByteArray msg_recv = client->readAll();
        QString recv = QString::fromUtf8(msg_recv);
        qDebug()<<"接收到了！"<<recv;
        if(recv == "1")
        {
            //组织要发送的消息
            QString msg = name_trader_text->text() + '\0';
            //发送消息
            client->write(msg.toLocal8Bit());
            client->waitForReadyRead();
            QByteArray msg_recv1 = client->readAll();
            QString recv1 = QString::fromUtf8(msg_recv1);
            qDebug()<<"接收到了！"<<recv1;
            if(recv1 == "success")
            {
                o->setcontent(name_trader_text->text());
                emit jump_order();
            }
            else {
                QMessageBox::information(this,"提示","该商铺不存在");
                name_trader_text->clear();
            }
        }
    }
}
//把上一界面找到的用户名传进来
void usercil::setcontent(const QString text)
{
    name_usercil->setText("亲爱的，"+text+"用户，欢迎使用您的主页");
}
//连接
void usercil::connect_slot()
{
    qDebug()<<"普通用户主界面与服务器连接";
    //QMessageBox::information(this,"提示","成功与服务器连接");
}
//断开连接
void usercil::disconnected_slot()
{
    qDebug()<<"普通用户操作完毕，与服务器断开连接";
    //QMessageBox::information(this,"提示","成功与服务器断开连接");
    this->close();
}
//读取数据
void usercil::readyRead_slot()
{

}
