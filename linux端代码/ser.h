#ifndef SER_H
#define SER_H
#include <myhead.h>
#include <sys/epoll.h>

//http端口号以及ip设置
#define SER_PORT 8888          //服务器端口号
#define SER_IP "192.168.127.59" //服务器ip地址

/*****************结构体********************/
//用户表单：用户名，账户（0普通用户，1骑手，2商家），密码
struct user
{
    char username[20];
    int account;
    int password;
};
//订单表单：订单编号，订单状态(0未接单，1配送中，2已送达），下单商铺名,下单菜名，菜品单价
struct order
{
    char *num;
    char *state;
    char *name_trader;
    char *name_menu;
    char *price;
};
//商家信息数据库（一个商家一个表单）:菜名，菜单价
struct trader
{
    char name_menu[20];
    int price;
};
/*****************函数*********************/
//创建数据库函数
void create_sqlite();
//事件1：登录函数
char *login(char buf[128]);
//事件2：注册函数
char *enroll(char buf[128]);
//事件3：用户客户端显示所有商铺函数
int usercil_get_alltrader(char *namesum[20]);
//事件4：用户客户端点菜界面获得某商店所有菜品
int usercil_order_get_allmenu(const char buf[128], char *namesum[20], char *pricesum[20]);
//事件5：用户客户端点菜界面点某店某菜
char *usercil_order_ordermenu(char buf[128]);
//事件6：商家客户端获取该店所有菜品
int trader_get_allmenu(const char buf[128], char *namesum[20], char *pricesum[20]);
//事件7：商家客户端上架菜品
char *trader_add_menu(char buf[128]);
//事件8：商家客户端下架菜品
char *trader_del_menu(char buf[128]);
//事件9：骑手客户端查看所有订单
int deliveriman_check(char *num_t[20],char *state_t[20],char *name_trader_t[20],char *name_menu_t[20],char *price_t[20]);
//事件10：骑手客户端接下订单
char *deliveriman_recv(const char buf[128]);
//事件11：骑手客户端完成订单
char *deliveriman_finish(const char buf[128]);
//事件12：检查是否存在这个餐厅表单
char *trader_cunzai(const char buf[128]);
//事件13：管理员查看所有用户信息
int users_check(char *namesum[20],char *accountsum[20],char *passwordsum[20]);

#endif
