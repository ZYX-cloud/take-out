#ifndef WIDGET_H
#define WIDGET_H

#include <enroll.h>     
#include <usercil.h>
#include <deliveriman.h>
#include <trader.h>
#include <guanli.h>

#include <QWidget>
#include <QDebug>
#include <QPushButton>//按钮
#include <QLabel>     //文本
#include <QLineEdit>  //行编辑器
#include <QDebug>     //输出
#include <QIcon>
#include <QMovie>     //动态图
#include <QMessageBox>//消息框
#include <QTcpSocket>     //客户端套接字类

QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();
public slots:
    void user_login_clicked();//用户登录按键槽函数
    void deliveriman_login_clicked();//骑手登录按键槽函数
    void trader_login_clicked();//商铺登录按键槽函数
    void enroll_push_clicked();//注册按键槽函数
    void admin_clicked();//管理员按键槽函数
    /*************通信函数****************/
    void connect_slot();             //自定义处理connected信号的槽函数
    void disconnected_slot();        //断开连接信号
    void readyRead_slot();           //读取消息


signals:
    void jump_enroll();      //跳转到注册界面
    void jump_usercil();     //跳转到普通用户界面
    void jump_deliveriman(); //跳转到骑手用户界面
    void jump_trader();     //跳转到商铺用户界面
    void jump_guanli();     //跳转到管理员界面

private:
    Ui::Widget *ui;
    /*********组件*********/
    QPushButton *user_login;           //用户登录按钮
    QPushButton *deliveriman_login;    //骑手登录按钮
    QPushButton *trader_login;         //商家登录按钮
    QPushButton *admin;                //管理员登录按钮
    QPushButton *enroll_push;          //注册按钮
    QLabel *account;                   //账户标识
    QLabel *password;                  //密码标识
    QLineEdit *account_text;           //账户文本
    QLineEdit *password_text;          //密码文本
    /****打开其他界面****/
    //注册界面
    enroll *e;
    //登陆界面
    usercil *u;
    trader *t;
    deliveriman *d;
    guanli *g;
    /************用于通信**************/
    QTcpSocket *client;     //套接字指针

};

#endif // WIDGET_H
