#ifndef TRADER_H
#define TRADER_H

#include "config.h"
#include <QWidget>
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
class trader;
}

class trader : public QWidget
{
    Q_OBJECT

public:
    explicit trader(QWidget *parent = nullptr);
    ~trader();
public slots:
    void jump_trader();//界面跳转槽函数
    void new_menu_clicked();//上架菜品按键函数
    void del_menu_clicked();//下架菜品按键函数
    void get_menu_clicked();//获取所有菜品按键函数
    void setcontent(const QString text);//用于把上一个界面的店铺名带过来的函数
    /*************通信函数****************/
    void connect_slot();             //自定义处理connected信号的槽函数
    void disconnected_slot();        //断开连接信号
    void readyRead_slot();           //读取消息

private:
    Ui::trader *ui;
    QPushButton *new_menu;           //上架菜品
    QPushButton *del_menu;           //下架菜品
    QPushButton *get_menu;           //获取该店面所有菜品
    QLabel *name_menu;               //菜名标识
    QLabel *price;                   //菜品单价标识
    QLabel *name_trader;             //店铺名
    QLineEdit *name_menu_text;       //菜名文本
    QLineEdit *price_text;           //菜品单价文本
    QTableWidget *show_menu;         //展示所有菜品在这个表(3*10：编号，菜名，单价)
    /************用于通信**************/
    QTcpSocket *client;     //套接字指针
};

#endif // TRADER_H
