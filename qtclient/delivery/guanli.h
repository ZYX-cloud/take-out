#ifndef GUANLI_H
#define GUANLI_H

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
#include <QTableWidget>//表单

namespace Ui {
class guanli;
}

class guanli : public QWidget
{
    Q_OBJECT

public:
    explicit guanli(QWidget *parent = nullptr);
    ~guanli();
public slots:
    void jump_guanli();//界面跳转槽函数
    void users_recv_clicked();//获取所有用户信息槽函数
    /*************通信函数****************/
    void connect_slot();             //自定义处理connected信号的槽函数
    void disconnected_slot();        //断开连接信号
    void readyRead_slot();           //读取消息

private:
    Ui::guanli *ui;
    QPushButton *users_recv;   //获取所有成员信息
    QTableWidget *show_users;         //展示所有菜品在这个表(3*10：编号，菜名，单价)
    /************用于通信**************/
    QTcpSocket *client;     //套接字指针
};

#endif // GUANLI_H
