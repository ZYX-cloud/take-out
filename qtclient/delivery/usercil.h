#ifndef USERCIL_H
#define USERCIL_H

#include "config.h"
#include <QWidget>
#include <order.h>
#include <QPushButton>//按钮
#include <QLabel>     //文本
#include <QLineEdit>  //行编辑器
#include <QDebug>     //输出
#include <QIcon>
#include <QMovie>     //动态图
#include <QMessageBox>//消息框
#include <QTableWidget>//表单
#include <QTcpSocket>     //客户端套接字类

namespace Ui {
class usercil;
}

class usercil : public QWidget
{
    Q_OBJECT

public:
    explicit usercil(QWidget *parent = nullptr);
    ~usercil();
public slots:
    void jump_usercil();//界面跳转槽函数
    void get_trader_clicked();//显示所有商铺按键
    void choose_trader_clicked();//跳转点菜界面按键
    void setcontent(const QString text);//用于把上一个界面的店铺名带过来的函数
    /*************通信函数****************/
    void connect_slot();             //自定义处理connected信号的槽函数
    void disconnected_slot();        //断开连接信号
    void readyRead_slot();           //读取消息
signals:
    void jump_order();//跳转到点菜界面

private:
    Ui::usercil *ui;
    QPushButton *get_trader;     //获取所有商铺名
    QPushButton *choose_trader;        //进入某商店点餐
    QLabel *name_trader;               //商铺名
    QLabel *name_usercil;              //用户名
    QLineEdit *name_trader_text;       //商铺名文本
    QTableWidget *show_trader;         //展示所有商铺在这个表(2*10)
    //跳转到其他界面
    order *o;
    /************用于通信**************/
    QTcpSocket *client;     //套接字指针
};

#endif // USERCIL_H
