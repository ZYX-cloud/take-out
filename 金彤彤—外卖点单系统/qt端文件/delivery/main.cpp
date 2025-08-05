#include "widget.h"
#include "deliveriman.h"
#include "enroll.h"
#include "order.h"
#include "trader.h"
#include "usercil.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    Widget w;
    w.show();
/*
    deliveriman d;  //骑手界面
    d.show();
    enroll e;
    e.show();
    order o;   //用户在选定的商铺界面选择菜品界面
    o.show();
    trader t;   //商家界面
    t.show();
    usercil u;  //用户选择商铺界面
    u.show();

  */  return a.exec();
}
