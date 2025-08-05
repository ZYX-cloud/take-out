#include "trader.h"
#include "ui_trader.h"

trader::trader(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::trader)
{
    ui->setupUi(this);
    this->resize(400,400);
    /**************设置组件内容**************/
    //设置窗口标题
    this->setWindowTitle("商家客户端");

    //QPushbutton:获取菜单，上架餐品，下架餐品
    this->get_menu = new QPushButton("获取菜单",this);
    get_menu->resize(100,30);
    get_menu->move(30,30);

    this->new_menu = new QPushButton("上架餐品",this);
    new_menu->resize(150,30);
    new_menu->move(this->get_menu->x(),this->get_menu->y()+150);

    this->del_menu = new QPushButton("下架餐品",this);
    del_menu->resize(150,30);
    del_menu->move(this->new_menu->x()+180,this->get_menu->y()+150);

    //QLabel：餐品,单价标识
    this->name_menu = new QLabel(this);
    name_menu->resize(50,30);
    name_menu->move(this->get_menu->x(),this->get_menu->y()+80);
    name_menu->setText("餐品名:");
    name_menu->setScaledContents(true);
    this->price = new QLabel(this);
    price->resize(50,30);
    price->move(this->get_menu->x(),this->get_menu->y()+120);
    price->setText("菜单价:");
    price->setScaledContents(true);
    this->name_trader = new QLabel(this);
    name_trader->move(140,370);
    name_trader->resize(300,30);
    name_trader->setText("test");
    //name_trader->setText("亲爱的，***店主，欢迎使用您的主页");

    //QLineEdit：餐品名，单价文本
    this->name_menu_text = new QLineEdit(this);
    name_menu_text->resize(250,30);
    name_menu_text->move(this->get_menu->x()+60,this->get_menu->y()+80);
    this->price_text = new QLineEdit(this);
    price_text->resize(250,30);
    price_text->move(this->get_menu->x()+60,this->get_menu->y()+120);

    //QTableWidget：餐品表单
    this->show_menu = new QTableWidget(10,3);
    show_menu->resize(450,300);
    show_menu->setHorizontalHeaderLabels(QStringList() << "序号" << "菜品名" << "单价" );
    /********************连接************************/
    connect(this->new_menu, &QPushButton::clicked, this, &trader::new_menu_clicked);
    connect(this->del_menu, &QPushButton::clicked, this, &trader::del_menu_clicked);
    connect(this->get_menu, &QPushButton::clicked, this, &trader::get_menu_clicked);
    /**************通信部分连接*******************/
    //用于客户端的
    client = new QTcpSocket(this);
    connect(client, &QTcpSocket::connected, this, &trader::connect_slot);
    connect(client, &QTcpSocket::readyRead, this, &trader::readyRead_slot);
    connect(client, &QTcpSocket::disconnected, this, &trader::disconnected_slot);
}

trader::~trader()
{
    delete ui;
}
//界面跳转槽函数
void trader::jump_trader()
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
//上架菜品按键函数
void trader::new_menu_clicked()
{
    if(name_menu_text->text().isEmpty() | price_text->text().isEmpty())
    {
        QMessageBox::information(this,"提示","请输入要上架的菜品名/菜单价");
    }else
    {
        //事件7
        //组织要发送的消息
        QString msg = "7";
        //发送消息
        client->write(msg.toLocal8Bit());
        //收到1（收到），发送菜品名和单价给服务器端
        //从套接字中读取数据并转换成Qstring格式
        client->waitForReadyRead();
        QByteArray msg_recv = client->readAll();
        QString recv1 = QString::fromUtf8(msg_recv);
        qDebug()<<"接收到了！"<<recv1;
        if(recv1 == "1")
        {
            //把用户信息发送过去
            QString name_menu_t = name_menu_text->text();
            QString price_t = price_text->text();
            QString trader_t = name_trader->text();
            QString msg_cil = name_menu_t + ":" + price_t + ":" + trader_t + '\0';
            qDebug()<<msg_cil;
            client->write(msg_cil.toLocal8Bit());
            client->waitForReadyRead();
            QByteArray msg_recv = client->readAll();
            QString recv2 = QString::fromUtf8(msg_recv);
            //4、接收到success，注册成功，接收到error注册失败
            //QString recv2 = "success";
            if(recv2 == "success")
            {
                QMessageBox::information(this,"提示","上架成功！");
                name_menu_text->clear();
                price_text->clear();
            }else if(recv2 == "error")
            {
                QMessageBox::information(this,"提示","上架失败");
                name_menu_text->clear();
                price_text->clear();
            }
        }
    }
}
//下架菜品按键函数
void trader::del_menu_clicked()
{

    if(name_menu_text->text().isEmpty())
    {
        QMessageBox::information(this,"提示","请输入要下架的菜品名");
    }else
    {
        //事件8
        //组织要发送的消息
        QString msg = "8";
        //发送消息
        client->write(msg.toLocal8Bit());
        //收到1（收到），发送菜品名和单价给服务器端
        //从套接字中读取数据并转换成Qstring格式
        client->waitForReadyRead();
        QByteArray msg_recv = client->readAll();
        QString recv1 = QString::fromUtf8(msg_recv);
        qDebug()<<"接收到了！"<<recv1;
        if(recv1 == "1")
        {
            QString name_menu_t = name_menu_text->text();
            QString trader_t = name_trader->text();
            QString msg_cil = name_menu_t + ":" + trader_t + '\0';
            client->write(msg_cil.toLocal8Bit());
            qDebug()<<msg_cil;
            client->waitForReadyRead();
            QByteArray msg_recv = client->readAll();
            QString recv2 = QString::fromUtf8(msg_recv);
            //4、接收到success，注册成功，接收到error注册失败
            //QString recv2 = "success";
            if(recv2 == "success")
            {
                QMessageBox::information(this,"提示","下架成功！");
                name_menu_text->clear();
            }else if(recv2 == "error")
            {
                QMessageBox::information(this,"提示","下架失败");
                name_menu_text->clear();
            }
        }
    }
}
//获取所有菜品按键函数
void trader::get_menu_clicked()
{
    //事件6
    //组织要发送的消息
    QString msg = "6";
    //发送消息
    client->write(msg.toLocal8Bit());
    //收到1（收到），发送菜品名和单价给服务器端
    //从套接字中读取数据并转换成Qstring格式
    client->waitForReadyRead();
    QByteArray msg_recv = client->readAll();
    QString recv1 = QString::fromUtf8(msg_recv);
    qDebug()<<"接收到了！"<<recv1;
    if(recv1 == "1")
    {
        QString name_trader_t = name_trader->text() + '\0';
        qDebug()<<name_trader_t;
        //发送消息
        client->write(name_trader_t.toLocal8Bit());
        //从套接字中读取数据并转换成Qstring格式
        client->waitForReadyRead();
        QByteArray msg_recv = client->readAll();
        QString recv2 = QString::fromUtf8(msg_recv);
        int k = recv2.toUInt();
        qDebug()<<"传来数据为："<<k;
        //接收到所有的菜品信息,写入下方表格
        //写入内容用的一会连接到按钮get_menu
        for (int row = 0; row < k; ++row) {
            client->waitForReadyRead();
            //接收到所有的菜名信息,写入下方表格
            QByteArray msg_recv = client->readAll();
            QString recv = QString::fromUtf8(msg_recv);
            qDebug()<<"接收到信息："<<recv;
            int n=row+1;
            QString str = QString::number(n);
            QTableWidgetItem *num = new QTableWidgetItem(str);
            QTableWidgetItem *item = new QTableWidgetItem(recv);
            show_menu->setItem(row,0,num);
            show_menu->setItem(row,1,item);
        }
        QString msg = "finish";
        //发送消息
        client->write(msg.toLocal8Bit());
        for (int row = 0; row < k; ++row) {
            client->waitForReadyRead();
            //接收到所有的价格信息,写入下方表格
            QByteArray msg_recv = client->readAll();
            QString recv = QString::fromUtf8(msg_recv);
            qDebug()<<"接收到信息："<<recv;
            QTableWidgetItem *item = new QTableWidgetItem(recv);
            show_menu->setItem(row,2,item);
        }
        show_menu->show();
    }
}
//把上一个界面的用户名传到这里
void trader::setcontent(const QString text)
{
    name_trader->setText(text);
}
//连接
void trader::connect_slot()
{
    qDebug()<<"商家界面与服务器连接";
    //QMessageBox::information(this,"提示","成功与服务器连接");
}
//断开连接
void trader::disconnected_slot()
{
    qDebug()<<"商家操作完毕，与服务器断开连接";
    //QMessageBox::information(this,"提示","成功与服务器断开连接");
    this->close();
}
//读取数据
void trader::readyRead_slot()
{

}
//获取用户名
