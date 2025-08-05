#include "enroll.h"
#include "ui_enroll.h"

enroll::enroll(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::enroll)
{
    ui->setupUi(this);
    this->resize(800,600);
    /**************设置组件内容**************/
    //设置窗口标题
    this->setWindowTitle("注册");
    //设置logo
    QLabel *lab1 = new QLabel(this);
    lab1->resize(800,200);
    lab1->setPixmap(QPixmap(":/pictrue/logo.png"));
    lab1->setScaledContents(true);

    //QPushbutton:用户注册、骑手注册、商家注册
    this->user_enroll = new QPushButton("用户注册",this);
    user_enroll->resize(100,30);
    user_enroll->move(230,380);
    user_enroll->setIcon(QIcon(":/pictrue/wodepeizhenshi.png"));

    this->deliveriman_enroll = new QPushButton("骑手注册",this);
    deliveriman_enroll->resize(this->user_enroll->size());
    deliveriman_enroll->move(this->user_enroll->x()+this->user_enroll->width()+30,this->user_enroll->y());
    deliveriman_enroll->setIcon(QIcon(":/pictrue/wodepeizhenshi.png"));

    this->trader_enroll = new QPushButton("商家注册",this);
    trader_enroll->resize(this->user_enroll->size());
    trader_enroll->move(this->deliveriman_enroll->x()+this->deliveriman_enroll->width()+30,this->user_enroll->y());
    trader_enroll->setIcon(QIcon(":/pictrue/wodepeizhenshi.png"));

    //QLabel：账号，密码标签
    this->account = new QLabel(this);
    account->resize(30,30);
    account->move(250,this->user_enroll->y()-120);
    account->setText("账号");
    this->password = new QLabel(this);
    password->resize(30,30);
    password->move(250,this->user_enroll->y()-70);
    password->setText("密码:");
    this->name = new QLabel(this);
    name->resize(30,30);
    name->move(250,this->user_enroll->y()-170);
    name->setText("用户名");
    this->remind = new QLabel(this);
    remind->resize(400,30);
    remind->move(230,420);
    remind->setText("注：用户账户开头为0，骑手账户开头为1，商铺账户开头为2");

    //QLineEdit：账号文本，密码文本
    this->account_text = new QLineEdit(this);
    account_text->resize(250,30);
    account_text->move(this->account->x()+this->account->width()+5,this->account->y());
    this->password_text = new QLineEdit(this);
    password_text->resize(250,30);
    password_text->move(this->password->x()+this->password->width()+5,this->password->y());
    password_text->setPlaceholderText("密码");          //设置占位文本
    password_text->setEchoMode(QLineEdit::Password);   //设置回显模式
    this->name_text = new QLineEdit(this);
    name_text->resize(250,30);
    name_text->move(this->name->x()+this->name->width()+5,this->name->y());
    /********************连接************************/
    connect(this->user_enroll, &QPushButton::clicked, this, &enroll::user_enroll_clicked);
    connect(this->deliveriman_enroll, &QPushButton::clicked, this, &enroll::deliver_enroll_clicked);
    connect(this->trader_enroll, &QPushButton::clicked, this, &enroll::trader_enroll_clicked);
    /**************通信部分连接*******************/
    //用于客户端的
    client = new QTcpSocket(this);
    connect(client, &QTcpSocket::connected, this, &enroll::connect_slot);
    connect(client, &QTcpSocket::readyRead, this, &enroll::readyRead_slot);
    connect(client, &QTcpSocket::disconnected, this, &enroll::disconnected_slot);


}

enroll::~enroll()
{
    delete ui;
}
//界面跳转槽函数
void enroll::jump_enroll()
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
//用户注册按键函数
void enroll::user_enroll_clicked()
{
    //1、判空后读取用户名文本，账户文本，密码文本
    if(account_text->text().isEmpty() | password_text->text().isEmpty() | name_text->text().isEmpty())
    {
        QMessageBox::information(this,"提示","请输入用户名/账号/密码");
    }
    else
    {
        QString account_t = account_text->text();
        QString password_t = password_text->text();
        QString name_t = name_text->text();
        QChar first = account_t.at(0);
        if(first == '0')
        {
            //2、向服务器端发送数字2，说明事件2（注册）发生
            //组织要发送的消息
            QString msg = "2";
            //发送消息
            client->write(msg.toLocal8Bit());
            //3、接收到服务器端返回的1（收到）后，把用户名文本，账户文本，密码文本都发送给服务器端
            //从套接字中读取数据并转换成Qstring格式
            client->waitForReadyRead();
            QByteArray msg_recv = client->readAll();
            QString recv1 = QString::fromUtf8(msg_recv);
            qDebug()<<"接收到了！"<<recv1;
            if(recv1 == "1")
            {
                //把用户信息发送过去
                QString msg_cil = name_t + ":" + account_t + ":" + password_t + '\0';

                client->write(msg_cil.toLocal8Bit());
                client->waitForReadyRead();
                QByteArray msg_recv = client->readAll();
                QString recv2 = QString::fromUtf8(msg_recv);
                //4、接收到success，注册成功，接收到error注册失败
                //QString recv2 = "success";
                if(recv2 == "success")
                {
                    QMessageBox::information(this,"提示","注册成功");
                    //断开连接
                    client->disconnectFromHost();
                }else if(recv2 == "error")
                {
                    QMessageBox::information(this,"提示","注册失败");
                }else
                {
                    QMessageBox::information(this,"提示", "运行错误请检查代码");
                }
            }
        }
        else
        {
            QMessageBox::information(this,"提示","您要注册的账户格式不对");
        }
        account_text->clear();
        password_text->clear();
        name_text->clear();
    }
}
//骑手注册按键函数
void enroll::deliver_enroll_clicked()
{
    //1、判空后读取用户名文本，账户文本，密码文本
    if(account_text->text().isEmpty() | password_text->text().isEmpty() | name_text->text().isEmpty())
    {
        QMessageBox::information(this,"提示","请输入用户名/账号/密码");
    }
    else
    {
        QString account_t = account_text->text();
        QString password_t = password_text->text();
        QString name_t = name_text->text();
        QChar first = account_t.at(0);
        if(first == '1')
        {
            //2、向服务器端发送数字2，说明事件2（注册）发生
            //组织要发送的消息
            QString msg = "2";
            //发送消息
            client->write(msg.toLocal8Bit());
            //3、接收到服务器端返回的1（收到）后，把用户名文本，账户文本，密码文本都发送给服务器端
            //从套接字中读取数据并转换成Qstring格式
            client->waitForReadyRead();
            QByteArray msg_recv = client->readAll();
            QString recv1 = QString::fromUtf8(msg_recv);
            qDebug()<<"接收到了！"<<recv1;
            if(recv1 == "1")
            {
                //把用户信息发送过去
                QString msg_cil = name_t + ":" + account_t + ":" + password_t + '\0';
                client->write(msg_cil.toLocal8Bit());
                client->waitForReadyRead();
                QByteArray msg_recv = client->readAll();
                QString recv2 = QString::fromUtf8(msg_recv);
                //4、接收到success，注册成功，接收到error注册失败
                //QString recv2 = "success";
                if(recv2 == "success")
                {
                    QMessageBox::information(this,"提示","注册成功");
                    //断开连接
                    client->disconnectFromHost();
                }else if(recv2 == "error")
                {
                    QMessageBox::information(this,"提示","注册失败");
                }else
                {
                    QMessageBox::information(this,"提示", "运行错误请检查代码");
                }
            }
        }
        else
        {
            QMessageBox::information(this,"提示","您要注册的账户格式不对");
        }
        account_text->clear();
        password_text->clear();
        name_text->clear();
    }
}
//商铺注册按键函数
void enroll::trader_enroll_clicked()
{
    //1、判空后读取用户名文本，账户文本，密码文本
    if(account_text->text().isEmpty() | password_text->text().isEmpty() | name_text->text().isEmpty())
    {
        QMessageBox::information(this,"提示","请输入用户名/账号/密码");
    }
    else
    {
        QString account_t = account_text->text();
        QString password_t = password_text->text();
        QString name_t = name_text->text();
        QChar first = account_t.at(0);
        if(first == '2')
        {
            //2、向服务器端发送数字2，说明事件2（注册）发生
            //组织要发送的消息
            QString msg = "2";
            //发送消息
            client->write(msg.toLocal8Bit());
            //3、接收到服务器端返回的1（收到）后，把用户名文本，账户文本，密码文本都发送给服务器端
            //从套接字中读取数据并转换成Qstring格式
            client->waitForReadyRead();
            QByteArray msg_recv = client->readAll();
            QString recv1 = QString::fromUtf8(msg_recv);
            qDebug()<<"接收到了！"<<recv1;
            if(recv1 == "1")
            {
                //把用户信息发送过去
                QString msg_cil = name_t + ":" + account_t + ":" + password_t + '\0';
                client->write(msg_cil.toLocal8Bit());
                client->waitForReadyRead();
                QByteArray msg_recv = client->readAll();
                QString recv2 = QString::fromUtf8(msg_recv);
                //4、接收到success，注册成功，接收到error注册失败
                //QString recv2 = "success";
                if(recv2 == "success")
                {
                    QMessageBox::information(this,"提示","注册成功");
                    //断开连接
                    client->disconnectFromHost();
                }else if(recv2 == "error")
                {
                    QMessageBox::information(this,"提示","注册失败");

                }else
                {
                    QMessageBox::information(this,"提示", "运行错误请检查代码");
                }
            }
        }
        else
        {
            QMessageBox::information(this,"提示","您要注册的账户格式不对");

        }
        account_text->clear();
        password_text->clear();
        name_text->clear();
    }
}
//连接
void enroll::connect_slot()
{
    qDebug()<<"注册界面与服务器连接";
    //QMessageBox::information(this,"提示","成功与服务器连接");
}
//断开连接
void enroll::disconnected_slot()
{
    qDebug()<<"注册完毕，与服务器断开连接";
    //QMessageBox::information(this,"提示","成功与服务器断开连接");
    this->close();
}
//读取数据
void enroll::readyRead_slot()
{

}
