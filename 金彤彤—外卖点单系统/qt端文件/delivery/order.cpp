#include "order.h"
#include "ui_order.h"

order::order(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::order)
{
    ui->setupUi(this);
    this->resize(400,400);
    /**************设置组件内容**************/
    //设置窗口标题
    this->setWindowTitle("用户点菜端");

    //QPushbutton:获取菜品，点菜

    this->get_menu = new QPushButton("获取菜品",this);
    get_menu->resize(100,30);
    get_menu->move(30,30);

    this->choose_menu = new QPushButton("点菜",this);
    choose_menu->resize(200,30);
    choose_menu->move(this->get_menu->x(),this->get_menu->y()+150);

    //QLabel：菜品名标识
    this->name_menu = new QLabel(this);
    name_menu->resize(30,30);
    name_menu->move(this->choose_menu->x(),this->get_menu->y()+80);
    name_menu->setText("菜品名：");
    name_menu->setScaledContents(true);
    this->name_trader = new QLabel(this);
    name_trader->resize(30,30);
    name_trader->move(this->choose_menu->x(),this->choose_menu->y()+40);
    name_trader->setText("店铺名：");
    name_trader->setScaledContents(true);
    this->name_num = new QLabel(this);
    name_num->resize(30,30);
    name_num->move(this->choose_menu->x(),this->choose_menu->y()+80);
    name_num->setText("编号：");
    name_num->setScaledContents(true);

    //QLineEdit：菜品名文本
    this->name_menu_text = new QLineEdit(this);
    name_menu_text->resize(250,30);
    name_menu_text->move(this->choose_menu->x()+60,this->get_menu->y()+80);
    this->name_trader_text = new QLineEdit(this);
    name_trader_text->resize(250,30);
    name_trader_text->move(this->choose_menu->x()+60,this->choose_menu->y()+40);
    this->name_num_text = new QLineEdit(this);
    name_num_text->resize(250,30);
    name_num_text->move(this->choose_menu->x()+60,this->choose_menu->y()+80);

    //QTableWidget：菜品展示表单
    this->show_menu = new QTableWidget(10,3);
    show_menu->resize(450,300);
    //show_menu->move(this->get_menu->x(),this->get_menu->y()+50);
    show_menu->setHorizontalHeaderLabels(QStringList() << "序号" << "菜品名" << "单价" );
    /********************连接************************/
    connect(this->get_menu, &QPushButton::clicked, this, &order::get_menu_clicked);
    connect(this->choose_menu, &QPushButton::clicked, this, &order::choose_menu_clicked);
    /**************通信部分连接*******************/
    //用于客户端的
    client = new QTcpSocket(this);
    connect(client, &QTcpSocket::connected, this, &order::connect_slot);
    connect(client, &QTcpSocket::readyRead, this, &order::readyRead_slot);
    connect(client, &QTcpSocket::disconnected, this, &order::disconnected_slot);



}

order::~order()
{
    delete ui;
}
//界面跳转槽函数
void order::jump_order()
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
//获得菜品按键函数
void order::get_menu_clicked()
{
    //向服务器端发送数字4，事件4（获取某商铺所有菜品）发生
    QString msg = "4";
    //发送消息
    client->write(msg.toLocal8Bit());
    //接收到1（收到）
    client->waitForReadyRead();
    QByteArray msg_recv = client->readAll();
    QString recv1 = QString::fromUtf8(msg_recv);
    qDebug()<<"接收到了！"<<recv1;
    if(recv1 == "1")
    {
        //发送店铺名给服务器端
        QString name_trader = name_trader_text->text();
        QString msg_cil = name_trader + '\0';
        qDebug()<<msg_cil;
        client->write(msg_cil.toLocal8Bit());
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
//点菜按键函数
void order::choose_menu_clicked()
{
    if(name_menu_text->text().isEmpty())
    {
        QMessageBox::information(this,"提示","请输入要点的菜名");
    }
    else
    {
        //像服务器端发送数字5，事件5（创建新订单/点菜）发生
        QString msg = "5";
        //发送消息
        client->write(msg.toLocal8Bit());
        //接收到1（收到）
        client->waitForReadyRead();
        QByteArray msg_recv = client->readAll();
        QString recv1 = QString::fromUtf8(msg_recv);
        qDebug()<<"接收到了！"<<recv1;
        if(recv1 == "1")
        {
            //把要点的菜名发生给服务器端
            QString name_trader_t = name_trader_text->text();
            QString name_menu_t = name_menu_text->text();
            QString name_num_t = name_num_text->text();
            QString msg_cil = name_num_t + ":" + name_trader_t + ":" + name_menu_t + '\0';
            qDebug()<<msg_cil;
            client->write(msg_cil.toLocal8Bit());
            //收到success点单成功，error点单失败
            client->waitForReadyRead();
            QByteArray msg_recv = client->readAll();
            QString recv2 = QString::fromUtf8(msg_recv);
            //QString recv2 = "success";
            if(recv2 == "success")
            {
                QMessageBox::information(this,"提示","点单成功，请等待骑手配送");
                client->disconnectFromHost();//断开连接
            }else
            {
                QMessageBox::information(this,"提示","点单失败，请检查您要点的菜品是否正确");
            }
        }
        name_menu_text->clear();//清空
    }
}
//用于把上一个界面的店铺名带过来
void order::setcontent(const QString text)
{
    name_trader_text->setText(text);
}
//连接
void order::connect_slot()
{
    qDebug()<<"用户点菜界面与服务器连接";
    //QMessageBox::information(this,"提示","成功与服务器连接");
}
//断开连接
void order::disconnected_slot()
{
    qDebug()<<"点菜完毕，与服务器断开连接";
    //QMessageBox::information(this,"提示","成功与服务器断开连接");
    this->close();
}
//读取数据
void order::readyRead_slot()
{

}
