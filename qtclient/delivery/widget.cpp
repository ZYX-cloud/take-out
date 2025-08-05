#include "widget.h"
#include "ui_widget.h"
#include <QDebug>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    /**************设置组件内容**************/
    //设置窗口标题
    this->setWindowTitle("登录");
    //设置logo
    QLabel *lab1 = new QLabel(this);
    lab1->resize(800,200);
    lab1->setPixmap(QPixmap(":/pictrue/OIP-C.jpg"));
    lab1->setScaledContents(true);

    //QPushbutton:用户登录、骑手登录、商家登录、注册、管理员登录
    this->user_login = new QPushButton("用户登录",this);
    user_login->resize(100,30);
    user_login->move(230,380);
    user_login->setIcon(QIcon(":/pictrue/wodepeizhenshi.png"));

    this->deliveriman_login = new QPushButton("骑手登录",this);
    deliveriman_login->resize(this->user_login->size());
    deliveriman_login->move(this->user_login->x()+this->user_login->width()+30,this->user_login->y());
    deliveriman_login->setIcon(QIcon(":/pictrue/wodepeizhenshi.png"));

    this->trader_login = new QPushButton("商家登录",this);
    trader_login->resize(this->user_login->size());
    trader_login->move(this->deliveriman_login->x()+this->deliveriman_login->width()+30,this->user_login->y());
    trader_login->setIcon(QIcon(":/pictrue/wodepeizhenshi.png"));

    this->enroll_push = new QPushButton("注册",this);
    enroll_push->resize(this->user_login->size());
    enroll_push->move(this->trader_login->x()+this->trader_login->width()+30,this->trader_login->y());
    enroll_push->setIcon(QIcon(":/pictrue/wodepeizhenshi.png"));

    this->admin = new QPushButton("管"属性编辑器" 中理员",this);
    admin->resize(this->user_login->size());
    admin->move(this->user_login->x()-140,this->trader_login->y());

    //QLabel：账号，密码标签
    this->account = new QLabel(this);
    account->resize(30,30);
    account->move(250,this->user_login->y()-120);
    account->setPixmap(QPixmap(":/pictrue/userName.jpg"));
    account->setScaledContents(true);
    this->password = new QLabel(this);
    password->resize(30,30);
    password->move(250,this->user_login->y()-70);
    password->setPixmap(QPixmap(":/pictrue/passwd.jpg"));
    password->setScaledContents(true);

    //QLineEdit：账号文本，密码文本
    this->account_text = new QLineEdit(this);
    account_text->resize(250,30);
    account_text->move(this->account->x()+this->account->width()+5,this->account->y());
    this->password_text = new QLineEdit(this);
    password_text->resize(250,30);
    password_text->move(this->password->x()+this->password->width()+5,this->password->y());
    password_text->setPlaceholderText("密码");          //设置占位文本
    password_text->setEchoMode(QLineEdit::Password);   //设置回显模式

    /********************连接************************/
    connect(this->user_login, &QPushButton::clicked, this, &Widget::user_login_clicked);
    connect(this->deliveriman_login, &QPushButton::clicked, this, &Widget::deliveriman_login_clicked);
    connect(this->trader_login, &QPushButton::clicked, this, &Widget::trader_login_clicked);
    connect(this->enroll_push, &QPushButton::clicked, this, &Widget::enroll_push_clicked);
    connect(this->admin,&QPushButton::clicked,this,&Widget::admin_clicked);
    //把跳转信号的按键槽函数连接到对应的界面槽函数
    e = new enroll;
    u = new usercil;
    t = new trader;
    d = new deliveriman;
    g = new guanli;
    connect(this,&Widget::jump_enroll,e,&enroll::jump_enroll);
    connect(this,&Widget::jump_usercil,u,&usercil::jump_usercil);
    connect(this,&Widget::jump_trader,t,&trader::jump_trader);
    connect(this,&Widget::jump_deliveriman,d,&deliveriman::jump_deliveriman);
    connect(this,&Widget::jump_guanli,g,&guanli::jump_guanli);
    /**************通信部分连接*******************/
    //用于客户端的
    // 使用连接管理器获取唯一socket实例
    client = ConnectionManager::getInstance()->getSocket();
    connect(client, &QTcpSocket::connected, this, &Widget::connect_slot);
    connect(client, &QTcpSocket::disconnected, this, &Widget::disconnected_slot);
}

Widget::~Widget()
{
    delete ui;
}

//用户登录按键槽函数
void Widget::user_login_clicked()
{
    //连接
    QString ip = SERVER_IP;        //ip
    QString port1 = SERVER_PORT;            //端口号
    quint16 port = port1.toUInt();   //端口号
    //调用套接字成员函数连接服务器
    qDebug()<<"开始连接！";
    client->connectToHost(ip,port);  //连接到服务器端
    
    ConnectionManager::getInstance()->getSocket();

    //1、获取账户文本和密码文本，验证账户文本第一位是不是0
    if(account_text->text().isEmpty() | password_text->text().isEmpty())
    {
        QMessageBox::information(this,"提示","请输入账户/密码");
    }
    else
    {
        QString account_t = account_text->text();
        QString password_t = password_text->text();
        QChar first_t = account_t.at(0);
        //如果为0，发送消息给服务器端
        if(first_t== '0')
        {
            //2、发送一个数字1给服务器端，意思为1号事件（登录）发生
            //组织要发送的消息
            QString msg = "1";
            //发送消息
            client->write(msg.toLocal8Bit());
            //3、如果接收到服务器端的回应1，则继续发送账户文本和密码文本去服务器端进行数据库比对
            //从套接字中读取数据并转换成Qstring格式
            client->waitForReadyRead();
            QByteArray msg_recv = client->readAll();
            QString recv1 = QString::fromUtf8(msg_recv);
            qDebug()<<"接收到了！"<<recv1;
            if(recv1 == "1")
            {
                //4、接收服务器端的比对结果(用户名）
                QString msg_cil = account_t + ":" + password_t + '\0';
                client->write(msg_cil.toLocal8Bit());
                //client->write(account_t.toLocal8Bit());
                client->waitForReadyRead();
                QByteArray msg_recv = client->readAll();
                QString recv2 = QString::fromUtf8(msg_recv);
                //QString recv2 = "00";
                //如果不是error，进入界面
                if(recv2 != "error")
                {
                    u->setcontent(recv2);
                    emit jump_usercil();
                    //this->close();
                    //断开连接
                    client->disconnectFromHost();
                    //当断开连接后，该客户端就会自动发射一个disconnected信号
                }
                //如果是，弹出消息框您的账户/密码输入错误请重新输入，并清空密码文本框
                else
                {
                    QMessageBox::information(this,"提示","您输入的账户或密码错误，请重新输入");
                    password_text->clear();
                }
            }
        }
        //不是0，直接弹出消息弹框：您的账户类型错误·，清重新输入，并清空文本框
        else
        {
            QMessageBox::information(this,"提示","您输入的账户类型错误，清重新输入");
            account_text->clear();
            password_text->clear();
        }
    }
}
//骑手登录按键槽函数
void Widget::deliveriman_login_clicked()
{
    //连接
    QString ip = SERVER_IP;        //ip
    QString port1 = SERVER_PORT;
    quint16 port = port1.toUInt();   //端口号
    //调用套接字成员函数连接服务器
    qDebug()<<"开始连接！";
    client->connectToHost(ip,port);
    //1、获取账户文本和密码文本，验证账户文本第一位是不是1
    if(account_text->text().isEmpty() | password_text->text().isEmpty())
    {
        QMessageBox::information(this,"提示","请输入账户/密码");
    }
    else
    {
        QString account_t = account_text->text();
        QString password_t = password_text->text();
        QChar first_t = account_t.at(0);
        //如果为1，发送消息给服务器端
        if(first_t== '1')
        {
            //2、发送一个数字1给服务器端，意思为1号事件（登录）发生
            QString msg = "1";
            //发送消息
            client->write(msg.toLocal8Bit());
            //3、如果接收到服务器端的回应1，则继续发送账户文本和密码文本去服务器端进行数据库比对
            //从套接字中读取数据并转换成Qstring格式
            client->waitForReadyRead();
            QByteArray msg_recv = client->readAll();
            QString recv1 = QString::fromUtf8(msg_recv);
            qDebug()<<"接收到了！"<<recv1;
            if(recv1 == "1")
            {
                //4、接收服务器端的比对结果
                //4、接收服务器端的比对结果(用户名）
                QString msg_cil = account_t + ":" + password_t + '\0';
                client->write(msg_cil.toLocal8Bit());
                client->waitForReadyRead();
                QByteArray msg_recv = client->readAll();
                QString recv2 = QString::fromUtf8(msg_recv);
                //QString recv2 = "success";
                //如果不是error，进入界面
                if(recv2 != "error")
                {
                    d->setcontent(recv2);
                    //d->get_myorder_clicked(account_text->text());
                    //d->choose_order_clicked(account_t);
                    emit jump_deliveriman();
                    //this->close();
                    //断开连接
                    client->disconnectFromHost();
                    //当断开连接后，该客户端就会自动发射一个disconnected信号
                }
                //如果是，弹出消息框您的账户/密码输入错误请重新输入，并清空密码文本框
                else
                {
                    QMessageBox::information(this,"提示","您输入的账户或密码错误，请重新输入");
                    password_text->clear();
                }
            }
        }

        //不是1，直接弹出消息弹框：您的账户类型错误·，清重新输入，并清空文本框
        else
        {
            QMessageBox::information(this,"提示","您输入的账户类型错误，清重新输入");
            account_text->clear();
            password_text->clear();
        }
    }
}
//商铺登录按键槽函数
void Widget::trader_login_clicked()
{
    //连接
    QString ip = SERVER_IP;        //ip
    QString port1 = SERVER_PORT;
    quint16 port = port1.toUInt();   //端口号
    //调用套接字成员函数连接服务器
    qDebug()<<"开始连接！";
    client->connectToHost(ip,port);
    //1、获取账户文本和密码文本，验证账户文本第一位是不是2
    if(account_text->text().isEmpty() | password_text->text().isEmpty())
    {
        QMessageBox::information(this,"提示","请输入账户/密码");
    }
    else
    {
        QString account_t = account_text->text();
        QString password_t = password_text->text();
        QChar first_t = account_t.at(0);
        //如果为2，发送消息给服务器端
        if(first_t== '2' )
        {
            //2、发送一个数字1给服务器端，意思为1号事件（登录）发生
            QString msg = "1";
            //发送消息
            client->write(msg.toLocal8Bit());
            //3、如果接收到服务器端的回应1，则继续发送账户文本和密码文本去服务器端进行数据库比对
            //从套接字中读取数据并转换成Qstring格式
            client->waitForReadyRead();
            QByteArray msg_recv = client->readAll();
            QString recv1 = QString::fromUtf8(msg_recv);
            qDebug()<<"接收到了！"<<recv1;
            if(recv1 == "1")
            {
                //4、接收服务器端的比对结果
                QString msg_cil = account_t + ":" + password_t + '\0';
                client->write(msg_cil.toLocal8Bit());
                client->waitForReadyRead();
                QByteArray msg_recv = client->readAll();
                QString recv2 = QString::fromUtf8(msg_recv);
                //QString recv2 = "success";
                //如果不是error，进入界面
                if(recv2 != "error")
                {
                    t->setcontent(recv2);
                    emit jump_trader();
                    //this->close();
                    //断开连接
                    client->disconnectFromHost();
                    //当断开连接后，该客户端就会自动发射一个disconnected信号
                }
                //如果是，弹出消息框您的账户/密码输入错误请重新输入，并清空密码文本框
                else
                {
                    QMessageBox::information(this,"提示","您输入的账户或密码错误，请重新输入");
                    password_text->clear();
                }
            }
        }

        //不是2，直接弹出消息弹框：您的账户类型错误·，清重新输入，并清空文本框
        else
        {
            QMessageBox::information(this,"提示","您输入的账户类型错误，清重新输入");
            account_text->clear();
            password_text->clear();
        }
    }
}
//注册按键槽函数
void Widget::enroll_push_clicked()
{
    emit jump_enroll();
}
//管理员登录按键槽函数
void Widget::admin_clicked()
{
    if(account_text->text().isEmpty() | password_text->text().isEmpty())
    {
        QMessageBox::information(this,"提示","请输入账户/密码");
    }
    else
    {
        QString account_t = account_text->text();
        QString password_t = password_text->text();
        if(account_t == "admin" && password_t == "1")
        {
            //跳转界面
            emit jump_guanli();
            qDebug()<<"finish";
        }
        else
        {
            QMessageBox::information(this,"提示","您输入的账户类型错误，清重新输入");
            account_text->clear();
            password_text->clear();
        }
    }
}
//连接
void Widget::connect_slot()
{
    qDebug()<<"登录界面与服务器连接";
    //QMessageBox::information(this,"提示","成功与服务器连接");
}
//断开连接
void Widget::disconnected_slot()
{
    qDebug()<<"登陆成功，与服务器断开连接";
    //QMessageBox::information(this,"提示","成功与服务器断开连接");
    this->close();
}
// 读取数据
//void Widget::readyRead_slot()
//{

//}
