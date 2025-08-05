#include "deliveriman.h"
#include "ui_deliveriman.h"

deliveriman::deliveriman(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::deliveriman)
{
    ui->setupUi(this);
    this->resize(400,400);
    /**************设置组件内容**************/
    //设置窗口标题
    this->setWindowTitle("骑手客户端");

    //QPushbutton:获取菜品，点菜
    this->get_order = new QPushButton("获取订单",this);
    get_order->resize(100,30);
    get_order->move(30,30);
/*
    this->get_order = new QPushButton("我的订单",this);
    get_order->resize(100,30);
    get_order->move(200,30);
*/
    this->choose_order = new QPushButton("接单",this);
    choose_order->resize(200,30);
    choose_order->move(this->get_order->x(),this->get_order->y()+150);

    this->finish_order = new QPushButton("完成订单",this);
    finish_order->resize(200,30);
    finish_order->move(this->get_order->x(),this->choose_order->y()+50);

    //QLabel：订单编号识
    this->name_order = new QLabel(this);
    name_order->resize(30,30);
    name_order->move(this->choose_order->x(),this->get_order->y()+80);
    name_order->setText("订单号：");
    name_order->setScaledContents(true);
    this->name_deliveriman = new QLabel(this);
    name_deliveriman->move(140,370);
    name_deliveriman->resize(300,30);
    //name_deliveriman->setText("亲爱的，***骑手，欢迎使用您的主页");

    //QLineEdit：订单编号文本
    this->name_order_text = new QLineEdit(this);
    name_order_text->resize(250,30);
    name_order_text->move(this->choose_order->x()+60,this->get_order->y()+80);

    //QTableWidget：订单展示表单
    this->show_order = new QTableWidget(20,5);
    show_order->resize(750,300);
    show_order->move(this->get_order->x(),this->get_order->y()+50);
    //展示所有订单在这个表(10*10：编号，状态，商铺名，菜名，单价，（送货地址），（联系电话），（取货地址），（系统时间），（接单骑手名）)
    show_order->setHorizontalHeaderLabels(QStringList() << "编号" << "订单状态" << "店铺名" << "菜名" << "单价" );

    /********************连接************************/
    connect(this->get_order, &QPushButton::clicked, this, &deliveriman::get_order_clicked);
    //connect(this->get_myorder,&QPushButton::clicked,this,&deliveriman::get_myorder_clicked);
    connect(this->choose_order, &QPushButton::clicked, this, &deliveriman::choose_order_clicked);
    connect(this->finish_order, &QPushButton::clicked, this, &deliveriman::finish_order_clicked);
    /**************通信部分连接*******************/
    //用于客户端的
    client = new QTcpSocket(this);
    connect(client, &QTcpSocket::connected, this, &deliveriman::connect_slot);
    connect(client, &QTcpSocket::readyRead, this, &deliveriman::readyRead_slot);
    connect(client, &QTcpSocket::disconnected, this, &deliveriman::disconnected_slot);


}

deliveriman::~deliveriman()
{
    delete ui;
}
//界面跳转槽函数
void deliveriman::jump_deliveriman()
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
//获得所有订单信息按键函数
void deliveriman::get_order_clicked()
{
    //事件9
    //组织要发送的消息
    QString msg = "9";
    //发送消息
    client->write(msg.toLocal8Bit());
    //接收行数
    client->waitForReadyRead();
    QByteArray msg_recv1 = client->readAll();
    QString recv = QString::fromUtf8(msg_recv1);
    int k = recv.toUInt();
    qDebug()<<"传来数据为："<<k;
    //组织要发送的消息
    QString msg_ok = "ok";
    //发送消息
    client->write(msg.toLocal8Bit());
    //收到所有的订单信息到下方表单中
    for (int row = 0; row < k; ++row)
    {
        client->waitForReadyRead();
        QByteArray msg_recv2 = client->readAll();
        QString recv1 = QString::fromUtf8(msg_recv2);
        qDebug()<<"接收到信息："<<recv1;
        QTableWidgetItem *item1 = new QTableWidgetItem(recv1);
        show_order->setItem(row,0,item1);
        client->waitForReadyRead();
        QByteArray msg_recv3 = client->readAll();
        QString recv2 = QString::fromUtf8(msg_recv3);
        qDebug()<<"接收到信息："<<recv2;
        QTableWidgetItem *item2 = new QTableWidgetItem(recv2);
        show_order->setItem(row,1,item2);
        client->waitForReadyRead();
        QByteArray msg_recv4 = client->readAll();
        QString recv3 = QString::fromUtf8(msg_recv4);
        qDebug()<<"接收到信息："<<recv3;
        QTableWidgetItem *item3 = new QTableWidgetItem(recv3);
        show_order->setItem(row,2,item3);

        client->waitForReadyRead();
        QByteArray msg_recv5 = client->readAll();
        QString recv4 = QString::fromUtf8(msg_recv5);
        qDebug()<<"接收到信息："<<recv4;
        QTableWidgetItem *item4 = new QTableWidgetItem(recv4);
        show_order->setItem(row,3,item4);

        client->waitForReadyRead();
        QByteArray msg_recv6 = client->readAll();
        QString recv5 = QString::fromUtf8(msg_recv6);
        qDebug()<<"接收到信息："<<recv5;
        QTableWidgetItem *item5 = new QTableWidgetItem(recv5);
        show_order->setItem(row,4,item5);
    }
    show_order->show();
}
//接下订单按键函数
void deliveriman::choose_order_clicked()
{

    if(name_order_text->text().isEmpty())
    {
        QMessageBox::information(this,"提示","请输入要接的订单编号");
    }
    else
    {
        //事件10
        //组织要发送的消息
        QString msg = "10";
        //发送消息
        client->write(msg.toLocal8Bit());
        //收到1（收到），发送订单编号给服务器端，确认是否为未接单订单，如果是修改订单状态，如果不是返回error
        //从套接字中读取数据并转换成Qstring格式
        client->waitForReadyRead();
        QByteArray msg_recv = client->readAll();
        QString recv1 = QString::fromUtf8(msg_recv);
        qDebug()<<"接收到了！"<<recv1;
        if(recv1 == "1")
        {
            QString name_order_t = name_order_text->text();
            //把订单信息发送过去
            //QString msg_cil = name_order_t + text + '\0';
            QString msg_cil = name_order_t + '\0';
            client->write(msg_cil.toLocal8Bit());
            client->waitForReadyRead();
            QByteArray msg_recv = client->readAll();
            QString recv2 = QString::fromUtf8(msg_recv);
            //QString recv2 = "success";
            if(recv2 == "success")
            {
                //接单成功
                QMessageBox::information(this,"提示","接单成功！");

            }else if(recv2 == "error")
            {
                //接单失败，该订单已经被别人接走了
                QMessageBox::information(this,"提示","接单失败！该订单已被接走");
            }
            name_order_text->clear();
        }
    }
}
//完成订单按键函数
void deliveriman::finish_order_clicked()
{
    if(name_order_text->text().isEmpty())
    {
        QMessageBox::information(this,"提示","请输入完成的订单编号");
    }
    else
    {
        //事件11
        //组织要发送的消息
        QString msg = "11";
        //发送消息
        client->write(msg.toLocal8Bit());
        //收到1（收到），发送订单编号给服务器端，确认是否为已接单订单，如果是修改订单状态，如果不是返回error
        //从套接字中读取数据并转换成Qstring格式
        client->waitForReadyRead();
        QByteArray msg_recv = client->readAll();
        QString recv1 = QString::fromUtf8(msg_recv);
        qDebug()<<"接收到了！"<<recv1;
        if(recv1 == "1")
        {
            QString name_order_t = name_order_text->text();
            //把订单信息发送过去
            QString msg_cil = name_order_t + '\0';
            client->write(msg_cil.toLocal8Bit());
            client->waitForReadyRead();
            QByteArray msg_recv = client->readAll();
            QString recv2 = QString::fromUtf8(msg_recv);
            //QString recv2 = "success";
            if(recv2 == "success")
            {
                //订单完成
                QMessageBox::information(this,"提示","订单已送达！");
            }else if(recv2 == "error")
            {
                //完成订单失败
                QMessageBox::information(this,"提示","订单编号错误，请检查您的订单");
            }
            name_order_text->clear();
        }
    }
}
//获得本人接下的订单函数
/*
void deliveriman::get_myorder_clicked(const QString text)
{
    //事件14
    //组织要发送的消息
    QString msg = "14";
    //发送消息
    client->write(msg.toLocal8Bit());
    //组织要发送的消息(骑手账户）
    QString msg_new = text + '\0';
    //发送消息
    client->write(msg.toLocal8Bit());
    //接收行数
    client->waitForReadyRead();
    QByteArray msg_recv1 = client->readAll();
    QString recv = QString::fromUtf8(msg_recv1);
    int k = recv.toUInt();
    qDebug()<<"传来数据为："<<k;
    //组织要发送的消息
    QString msg_ok = "ok";
    //发送消息
    client->write(msg.toLocal8Bit());
    //收到所有的订单信息到下方表单中
    for (int row = 0; row < k; ++row)
    {
        client->waitForReadyRead();
        QByteArray msg_recv2 = client->readAll();
        QString recv1 = QString::fromUtf8(msg_recv2);
        qDebug()<<"接收到信息："<<recv1;
        QTableWidgetItem *item1 = new QTableWidgetItem(recv1);
        show_order->setItem(row,0,item1);
        client->waitForReadyRead();
        QByteArray msg_recv3 = client->readAll();
        QString recv2 = QString::fromUtf8(msg_recv3);
        qDebug()<<"接收到信息："<<recv2;
        QTableWidgetItem *item2 = new QTableWidgetItem(recv2);
        show_order->setItem(row,1,item2);
        client->waitForReadyRead();
        QByteArray msg_recv4 = client->readAll();
        QString recv3 = QString::fromUtf8(msg_recv4);
        qDebug()<<"接收到信息："<<recv3;
        QTableWidgetItem *item3 = new QTableWidgetItem(recv3);
        show_order->setItem(row,2,item3);

        client->waitForReadyRead();
        QByteArray msg_recv5 = client->readAll();
        QString recv4 = QString::fromUtf8(msg_recv5);
        qDebug()<<"接收到信息："<<recv4;
        QTableWidgetItem *item4 = new QTableWidgetItem(recv4);
        show_order->setItem(row,3,item4);

        client->waitForReadyRead();
        QByteArray msg_recv6 = client->readAll();
        QString recv5 = QString::fromUtf8(msg_recv6);
        qDebug()<<"接收到信息："<<recv5;
        QTableWidgetItem *item5 = new QTableWidgetItem(recv5);
        show_order->setItem(row,4,item5);

        client->waitForReadyRead();
        QByteArray msg_recv7 = client->readAll();
        QString recv6 = QString::fromUtf8(msg_recv7);
        qDebug()<<"接收到信息："<<recv6;
        QTableWidgetItem *item6 = new QTableWidgetItem(recv6);
        show_order->setItem(row,5,item6);
    }
    show_order->show();
}
*/
//把上一界面找到的用户名传进来
void deliveriman::setcontent(const QString text)
{
    name_deliveriman->setText("亲爱的，"+text+"用户，欢迎使用您的主页");
}
//连接
void deliveriman::connect_slot()
{
    qDebug()<<"骑手界面与服务器连接";
    //QMessageBox::information(this,"提示","成功与服务器连接");
}
//断开连接
void deliveriman::disconnected_slot()
{
    qDebug()<<"骑手操作完毕，与服务器断开连接";
    //QMessageBox::information(this,"提示","成功与服务器断开连接");
    this->close();
}
//读取数据
void deliveriman::readyRead_slot()
{

}
