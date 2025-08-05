#ifndef DELIVERIMAN_H
#define DELIVERIMAN_H

#include "config.h"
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
class deliveriman;
}

class deliveriman : public QWidget
{
    Q_OBJECT

public:
    explicit deliveriman(QWidget *parent = nullptr);
    ~deliveriman();
public slots:
    void jump_deliveriman();//界面跳转槽函数
    void get_order_clicked();//获得所有订单信息按键函数
    void choose_order_clicked();//接下订单按键函数
    void finish_order_clicked();//完成订单按键函数
    //void get_myorder_clicked(const QString text);//获得本人接下的订单函数
    void setcontent(const QString text);//用于把上一个界面的店铺名带过来的函数
    /*************通信函数****************/
    void connect_slot();             //自定义处理connected信号的槽函数
    void disconnected_slot();        //断开连接信号
    void readyRead_slot();           //读取消息

private:
    Ui::deliveriman *ui;
    QPushButton *get_order;           //获取所有订单
    QPushButton *choose_order;        //接某单
    QPushButton *finish_order;        //完成某单
    //QPushButton *get_myorder;         //获取我接下的订单
    QLabel *name_order;               //订单标识
    QLabel *name_deliveriman;         //骑手名称
    QLineEdit *name_order_text;       //订单编号文本
    QTableWidget *show_order;         //展示所有订单在这个表(10*10：编号，状态，商铺名，菜名，单价，（送货地址），（联系电话），（取货地址），（系统时间），（接单骑手名）)
    /************用于通信**************/
    QTcpSocket *client;     //套接字指针
};

#endif // DELIVERIMAN_H
