#ifndef ENROLL_H
#define ENROLL_H

#include "config.h"
#include <QWidget>
#include <QPushButton>//按钮
#include <QLabel>     //文本
#include <QLineEdit>  //行编辑器
#include <QDebug>     //输出
#include <QIcon>
#include <QMovie>     //动态图
#include <QMessageBox>//消息框
#include <QTcpSocket>     //客户端套接字类

namespace Ui {
class enroll;
}

class enroll : public QWidget
{
    Q_OBJECT

public:
    explicit enroll(QWidget *parent = nullptr);
    ~enroll();
public slots:
    void jump_enroll();//界面跳转槽函数
    void user_enroll_clicked();//用户注册按键函数
    void deliver_enroll_clicked();//骑手注册按键函数
    void trader_enroll_clicked();//商铺注册按键函数
    /*************通信函数****************/
    void connect_slot();             //自定义处理connected信号的槽函数
    void disconnected_slot();        //断开连接信号
    void readyRead_slot();           //读取消息

private:
    Ui::enroll *ui;
    /*********组件*********/
    QPushButton *user_enroll;           //用户注册按钮
    QPushButton *deliveriman_enroll;    //骑手注册按钮
    QPushButton *trader_enroll;         //商家注册按钮
    QLabel *name;                      //用户名标识
    QLabel *account;                   //账户标识
    QLabel *password;                  //密码标识
    QLabel *remind;                    //账户格式提醒
    QLineEdit *name_text;              //用户名
    QLineEdit *account_text;           //账户文本
    QLineEdit *password_text;          //密码文本
    /************用于通信**************/
    QTcpSocket *client;     //套接字指针
};

#endif // ENROLL_H
