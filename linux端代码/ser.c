#include "ser.h"

//创建数据库函数
void create_sqlite()
{
    //创建数据库
    sqlite3 *db = NULL;
    int res = sqlite3_open("./delivery_system.db", &db);
    if (res != SQLITE_OK)
    {
        perror("sqlite3_open error");
        return;
    }
    printf("sqlite3_open success\n");

    //创建用户表单
    char *errmsg_user = NULL; //用于获取错误
    //写入的sql语句
    char cmd_user[128] = {0};
    sprintf(cmd_user, "create table if not exists %s (%s char, %s int,%s int);", "users", "username", "account", "password");
    //对数据库进行操作
    if (sqlite3_exec(db, cmd_user, NULL, NULL, &errmsg_user) != SQLITE_OK)
    {
        perror("sqlite3_exec error");
        //释放errmsg空间
        sqlite3_free(errmsg_user);
        return;
    }
    printf("users create success\n");

    //创建订单表单
    char *errmsg_order = NULL; //用于获取错误
                               //写入的sql语句
    char cmd_order[128] = {0};
    sprintf(cmd_order, "create table if not exists %s (%s int, %s int,%s char, %s char,%s int,%s char);", "orders", "num", "state", "trader_name", "menu_name", "price","deliverman");
    //对数据库进行操作
    if (sqlite3_exec(db, cmd_order, NULL, NULL, &errmsg_order) != SQLITE_OK)
    {
        perror("sqlite3_exec error");
        //释放errmsg空间
        sqlite3_free(errmsg_order);
        return;
    }
    printf("orders create success\n");

    //创建商家信息统计表单
    char *errmsg_trader = NULL; //用于获取错误
                                //写入的sql语句
    char cmd_trader[128] = {0};
    sprintf(cmd_trader, "create table if not exists %s (%s int, %s char);", "traders", "num", "name");

    //对数据库进行操作
    if (sqlite3_exec(db, cmd_trader, NULL, NULL, &errmsg_trader) != SQLITE_OK)
    {
        perror("sqlite3_exec error");
        //释放errmsg空间
        sqlite3_free(errmsg_trader);
        return;
    }
    printf("traders create success\n");

    //创建骑手信息统计表单（后期补充内容）
    //把订单表分成，订单统计表记录订单编号和订单状态，剩下的一个订单一个表单用于存储点菜内容这样就可以点下多个菜品在一个订单中了

    return;
}

//事件1：登录函数
char *login(char buf[128])
{
    //先来看看我们的传入数据
    printf("%s\n", buf);
    char *buf_account = "";
    char *buf_password = "";
    buf_account = strtok(buf, " :");
    while (buf_account != NULL)
    {
        buf_password = strtok(NULL, " \0");
        break;
    }
    printf("%s:%s\n", buf_account, buf_password);

    //打开数据库,在users表单中进行内容查找
    //打开数据库
    sqlite3 *db = NULL;
    int res = sqlite3_open("./delivery_system.db", &db);
    if (res != SQLITE_OK)
    {
        perror("sqlite3_open error");
        return "error";
    }
    printf("sqlite3_open success\n");
    //为sqlite3_get_table做参数准备
    char **buff = NULL;  //字符串指针用于获取数据库中内容
    char *errmsg = NULL; //用于获取错误
    int h = 0;           //
    int w = 0;           //
    //写入的sql语句
    char cmd[128] = {0};
    sprintf(cmd, "select * from %s", "users");

    //对数据库进行操作
    if (sqlite3_get_table(db, cmd, &buff, &h, &w, &errmsg) != SQLITE_OK)
    {
        perror("sqlite3_exec error");
        return "error1";
    }

    for (int i = 0; i < h + 1; i++)
    {
        char *account = (buff + (w * i))[1];
        printf("%-12s\n", account);
        if (strcmp(account, buf_account) == 0)
        {
            char *password = (buff + (w * i))[2];
            printf("%-12s\n", password);
            if (strcmp(password, buf_password) == 0)
            {
                char *username = (buff + (w * i))[0];
                return username;
            }
        }
    }

    return "error2";
}

//事件2：注册函数
char *enroll(char buf[128])
{
    //先分解接收到的内容
    printf("%s\n", buf);
    char *buf_name = "";
    char *buf_account = "";
    char *buf_password = "";
    buf_name = strtok(buf, " :");
    while (buf_name != NULL)
    {
        buf_account = strtok(NULL, " :");
        break;
    }
    while (buf_account != NULL)
    {
        buf_password = strtok(NULL, " \0");
        break;
    }
    printf("%s:%s:%s\n", buf_name, buf_account, buf_password);
    //对数据库进行操作
    //打开数据库
    sqlite3 *db = NULL;
    int res = sqlite3_open("./delivery_system.db", &db);
    if (res != SQLITE_OK)
    {
        perror("sqlite3_open error");
        return "error";
    }
    printf("sqlite3_open success\n");
    //需要补充一个查看是否已经有该用户账户
    //为sqlite3_get_table做参数准备
    char **buff = NULL;  //字符串指针用于获取数据库中内容
    char *errmsg = NULL; //用于获取错误
    int h = 0;           //
    int w = 0;           //
    //写入的sql语句
    char cmd[128] = {0};
    sprintf(cmd, "select * from %s", "users");
    //对数据库进行操作
    if (sqlite3_get_table(db, cmd, &buff, &h, &w, &errmsg) != SQLITE_OK)
    {
        perror("sqlite3_exec error");
        return "error";
    }
    for (int i = 0; i < h + 1; i++)
    {
        char *account = (buff + (w * i))[1];
        printf("%-12s\n", account);
        if (strcmp(account, buf_account) == 0)
        {
            return "error";
        }
    }
    //准备sql语句
    char sql[128] = "";
    snprintf(sql, sizeof(sql), "insert into users values(\"%s\", \"%s\",\"%s\");", buf_name, buf_account, buf_password);
    //执行sql语句
    char *errmsg_creat = NULL; //用于接收错误信息
    //执行sql语句
    if (sqlite3_exec(db, sql, NULL, NULL, &errmsg_creat) != SQLITE_OK)
    {
        printf("Stu create error:%s\n", errmsg_creat);
        //释放errmsg空间
        sqlite3_free(errmsg_creat);
        return "error";
    }
    printf("注册成功\n");
    if (buf_account[0] == '2')
    {
        printf("是商家，为该商家创建表单\n");
        //创建该商家表单
        char *errmsg_trader = NULL; //用于获取错误
        //写入的sql语句
        char cmd_trader[128] = {0};
        sprintf(cmd_trader, "create table if not exists %s (%s char, %s int);", buf_name, "menuname", "menuprice");
        //对数据库进行操作
        if (sqlite3_exec(db, cmd_trader, NULL, NULL, &errmsg_trader) != SQLITE_OK)
        {
            perror("sqlite3_exec error");
            //释放errmsg空间
            sqlite3_free(errmsg_trader);
            return "error";
        }
        printf("tradersql create success\n");
    }
    return "success";
}

//事件3：用户客户端显示所有商铺函数
int usercil_get_alltrader(char *namesum[20])
{
    //打开数据库
    sqlite3 *db = NULL;
    int res = sqlite3_open("./delivery_system.db", &db);
    if (res != SQLITE_OK)
    {
        perror("sqlite3_open error");
        return -1;
    }
    printf("sqlite3_open success\n");
    //为sqlite3_get_table做参数准备
    char **buff = NULL;  //字符串指针用于获取数据库中内容
    char *errmsg = NULL; //用于获取错误
    int h = 0;           //
    int w = 0;           //
    //写入的sql语句
    char cmd[128] = {0};
    sprintf(cmd, "select * from %s", "users");
    //对数据库进行操作
    if (sqlite3_get_table(db, cmd, &buff, &h, &w, &errmsg) != SQLITE_OK)
    {
        perror("sqlite3_exec error");
        return -1;
    }
    int k = 0;
    for (int i = 0; i < h + 1; i++)
    {
        char *account = (buff + (w * i))[1];
        printf("%-12s\n", account);
        if (account[0] == '2')
        {
            printf("是商铺账户，把店铺名导出\n");
            namesum[k] = (buff + (w * i))[0];
            //printf("%s\n",namesum[k]);
            k++;
        }
    }
    return k;
}

//事件4：用户客户端点菜界面获得某商店所有菜品
int usercil_order_get_allmenu(const char buf[128], char *namesum[20], char *pricesum[20])
{
    //打开数据库
    sqlite3 *db = NULL;
    int res = sqlite3_open("./delivery_system.db", &db);
    if (res != SQLITE_OK)
    {
        perror("sqlite3_open error");
        return -1;
    }
    printf("sqlite3_open success\n");
    //为sqlite3_get_table做参数准备
    char **buff = NULL;  //字符串指针用于获取数据库中内容
    char *errmsg = NULL; //用于获取错误
    int h = 0;           //
    int w = 0;           //
    //写入的sql语句
    char cmd[128] = {0};
    sprintf(cmd, "select * from %s", buf);
    //对数据库进行操作
    if (sqlite3_get_table(db, cmd, &buff, &h, &w, &errmsg) != SQLITE_OK)
    {
        perror("sqlite3_exec error");
        return -1;
    }
    int k = 0;
    for (int i = 1; i < h + 1; i++)
    {
        namesum[k] = (buff + (w * i))[0];
        pricesum[k] = (buff + (w * i))[1];
        printf("%s:%s\n", namesum[k], pricesum[k]);
        k++;
    }
    return k;
}

//事件5：用户客户端点菜界面点某店某菜
char *usercil_order_ordermenu(char buf[128])
{
    //先分解接收到的内容
    printf("%s\n", buf);
    char *buf_num = "";
    char *buf_trader = "";
    char *buf_menu = "";
    //把数据分割开
    buf_num = strtok(buf, " :");
    while (buf_num != NULL)
    {
        buf_trader = strtok(NULL, " :");
        break;
    }
    while (buf_trader != NULL)
    {
        buf_menu = strtok(NULL, " \0");
        break;
    }
    printf("%s:%s:%s\n", buf_num, buf_trader, buf_menu);
    //int num = (int *)buf_num;
    //对数据库进行操作
    //打开数据库
    sqlite3 *db = NULL;
    int res = sqlite3_open("./delivery_system.db", &db);
    if (res != SQLITE_OK)
    {
        perror("sqlite3_open error");
        return "error";
    }
    printf("sqlite3_open success\n");
    //在对应的店铺表单中查找该菜品价格
    //为sqlite3_get_table做参数准备
    char **buff = NULL;        //字符串指针用于获取数据库中内容
    char *errmsg_check = NULL; //用于获取错误
    int h = 0;                 //
    int w = 0;                 //
    //写入的sql语句
    char cmd[128] = {0};
    sprintf(cmd, "select * from %s", buf_trader);
    //对数据库进行操作
    if (sqlite3_get_table(db, cmd, &buff, &h, &w, &errmsg_check) != SQLITE_OK)
    {
        perror("sqlite3_exec error");
        return "error";
    }
    char *price = "";
    for (int i = 0; i < h + 1; i++)
    {
        char *menu = (buff + (w * i))[0];
        printf("%-12s\n", menu);
        if (strcmp(menu, buf_menu) == 0)
        {
            price = (buff + (w * i))[1];
            printf("查找到该菜品的价格为：%s\n", price);
        }
    }
    if (strcmp(price, "") == 0)
    {
        return "error";
    }
    //在订单表单中加入该条订单
    //准备sql语句
    char sql[128] = "";
    snprintf(sql, sizeof(sql), "insert into orders values(%s,%d,\"%s\", \"%s\",\"%s\");", buf_num, 0, buf_trader, buf_menu, price);
    //执行sql语句
    char *errmsg = NULL; //用于接收错误信息
    //执行sql语句
    if (sqlite3_exec(db, sql, NULL, NULL, &errmsg) != SQLITE_OK)
    {
        printf("Stu create error:%s\n", errmsg);
        //释放errmsg空间
        sqlite3_free(errmsg);
        return "error";
    }
    printf("点菜成功\n");
    return "success";
}

//事件6：商家客户端获取该店所有菜品
int trader_get_allmenu(const char buf[128], char *namesum[20], char *pricesum[20])
{
    //打开数据库
    sqlite3 *db = NULL;
    int res = sqlite3_open("./delivery_system.db", &db);
    if (res != SQLITE_OK)
    {
        perror("sqlite3_open error");
        return -1;
    }
    printf("sqlite3_open success\n");
    //为sqlite3_get_table做参数准备
    char **buff = NULL;  //字符串指针用于获取数据库中内容
    char *errmsg = NULL; //用于获取错误
    int h = 0;           //
    int w = 0;           //
    //写入的sql语句
    char cmd[128] = {0};
    sprintf(cmd, "select * from %s", buf);
    //对数据库进行操作
    if (sqlite3_get_table(db, cmd, &buff, &h, &w, &errmsg) != SQLITE_OK)
    {
        perror("sqlite3_exec error");
        return -1;
    }
    int k = 0;
    for (int i = 1; i < h + 1; i++)
    {
        namesum[k] = (buff + (w * i))[0];
        pricesum[k] = (buff + (w * i))[1];
        printf("%s:%s\n", namesum[k], pricesum[k]);
        k++;
    }
    return k;
}

//事件7：商家客户端上架菜品
char *trader_add_menu(char buf[128])
{
    //先分解接收到的内容
    printf("%s\n", buf);
    char *buf_trader = "";
    char *buf_menuname = "";
    char *buf_menuprice = "";
    //把数据分割开
    buf_menuname = strtok(buf, " :");
    while (buf_menuname != NULL)
    {
        buf_menuprice = strtok(NULL, " :");
        break;
    }
    while (buf_menuprice != NULL)
    {
        buf_trader = strtok(NULL, " \0");
        break;
    }

    printf("%s:%s:%s\n", buf_menuname, buf_menuprice, buf_trader);
    //对数据库进行操作
    //打开数据库
    sqlite3 *db = NULL;
    int res = sqlite3_open("./delivery_system.db", &db);
    if (res != SQLITE_OK)
    {
        perror("sqlite3_open error");
        return "error";
    }
    printf("sqlite3_open success\n");
    //在订单表单中加入该条订单
    //准备sql语句
    char sql[128] = "";
    snprintf(sql, sizeof(sql), "insert into %s values(\"%s\", \"%s\");", buf_trader, buf_menuname, buf_menuprice);
    //执行sql语句
    char *errmsg = NULL; //用于接收错误信息
    //执行sql语句
    if (sqlite3_exec(db, sql, NULL, NULL, &errmsg) != SQLITE_OK)
    {
        printf("Stu create error:%s\n", errmsg);
        //释放errmsg空间
        sqlite3_free(errmsg);
        return "error";
    }
    printf("上架菜品成功\n");
    return "success";
}

//事件8：商家客户端下架菜品
char *trader_del_menu(char buf[128])
{
    //先分解接收到的内容
    printf("%s\n", buf);
    char *buf_trader = "";
    char *buf_menuname = "";
    //把数据分割开
    buf_menuname = strtok(buf, " :");
    while (buf_menuname != NULL)
    {
        buf_trader = strtok(NULL, " \0");
        break;
    }
    printf("%s:%s\n", buf_menuname, buf_trader);
    //对数据库进行操作
    //打开数据库
    sqlite3 *db = NULL;
    int res = sqlite3_open("./delivery_system.db", &db);
    if (res != SQLITE_OK)
    {
        perror("sqlite3_open error");
        return "error";
    }
    printf("sqlite3_open success\n");
    //对某商家表单中的某条数据进行删除
    //准备sql语句
    char sql[128] = "";
    snprintf(sql, sizeof(sql), "delete from %s where menuname='%s' ", buf_trader, buf_menuname);
    //执行sql语句
    char *errmsg = NULL; //用于接收错误信息
    //执行sql语句
    if (sqlite3_exec(db, sql, NULL, NULL, &errmsg) != SQLITE_OK)
    {
        printf("Stu create error:%s\n", errmsg);
        //释放errmsg空间
        sqlite3_free(errmsg);
        return "error";
    }
    printf("下架菜品成功\n");
    return "success";
}

//事件9：骑手客户端查看所有订单
int deliveriman_check(char *num_t[20],char *state_t[20],char *name_trader_t[20],char *name_menu_t[20],char *price_t[20])
{
    //打开数据库
    sqlite3 *db = NULL;
    int res = sqlite3_open("./delivery_system.db", &db);
    if (res != SQLITE_OK)
    {
        perror("sqlite3_open error");
        return -1;
    }
    printf("sqlite3_open success\n");
    //为sqlite3_get_table做参数准备
    char **buff = NULL;  //字符串指针用于获取数据库中内容
    char *errmsg = NULL; //用于获取错误
    int h = 0;           //
    int w = 0;           //
    //写入的sql语句
    char cmd[128] = {0};
    sprintf(cmd, "select * from %s", "orders");
    //对数据库进行操作
    if (sqlite3_get_table(db, cmd, &buff, &h, &w, &errmsg) != SQLITE_OK)
    {
        perror("sqlite3_exec error");
        return -1;
    }
    int k = 0;
    for (int i = 1; i < h + 1; i++)
    {
        num_t[k] = (buff + (w * i))[0];
        state_t[k] = (buff + (w * i))[1];
        name_trader_t[k] = (buff + (w * i))[2];
        name_menu_t[k]= (buff + (w * i))[3];
        price_t[k] = (buff + (w * i))[4];
        k++;
    }
    return k;
}

//事件10：骑手客户端接下订单
char *deliveriman_recv(const char buf[128])
{
    printf("%s\n", buf);
    //对订单数据库进行操作
    //打开数据库
    sqlite3 *db = NULL;
    int res = sqlite3_open("./delivery_system.db", &db);
    if (res != SQLITE_OK)
    {
        perror("sqlite3_open error");
        return "error";
    }
    printf("sqlite3_open success\n");
    //先确认该订单是不是待接单订单
    //为sqlite3_get_table做参数准备
    char **buff = NULL;        //字符串指针用于获取数据库中内容
    char *errmsg_check = NULL; //用于获取错误
    int h = 0;                 //
    int w = 0;                 //
    //写入的sql语句
    char cmd[128] = {0};
    sprintf(cmd, "select * from %s", "orders");
    //对数据库进行操作
    if (sqlite3_get_table(db, cmd, &buff, &h, &w, &errmsg_check) != SQLITE_OK)
    {
        perror("sqlite3_exec error");
        return "error";
    }
    char *num = "";
    char *state = "";
    for (int i = 0; i < h + 1; i++)
    {
        num = (buff + (w * i))[0];
        printf("%-12s\n", num);
        if(strcmp(num,buf)==0)
        {
            state = (buff+(w*i))[1];
            if(strcmp(state,"0")!=0)
            {
                return "error";
            }
        }
    }
    //对某订单表单中的某条数据进行修改
    //准备sql语句
    char sql[128] = "";
    snprintf(sql, sizeof(sql), "update orders set state=1 where num=%s", buf);
    //执行sql语句
    char *errmsg = NULL; //用于接收错误信息
    //执行sql语句
    if (sqlite3_exec(db, sql, NULL, NULL, &errmsg) != SQLITE_OK)
    {
        printf("Stu create error:%s\n", errmsg);
        //释放errmsg空间
        sqlite3_free(errmsg);
        return "error";
    }
/*
        //准备sql语句
    char sqlnew[128] = "";
    snprintf(sqlnew, sizeof(sqlnew), "update orders set deliverman=%s where num=%s", buf_name,buf_num);
    //执行sql语句
    char *errmsgnew = NULL; //用于接收错误信息
    //执行sql语句
    if (sqlite3_exec(db, sqlnew, NULL, NULL, &errmsgnew) != SQLITE_OK)
    {
        printf("Stu create error:%s\n", errmsgnew);
        //释放errmsg空间
        sqlite3_free(errmsgnew);
        return "error";
    }
*/
    printf("接收订单成功\n");
    return "success";
}

//事件11：骑手客户端完成订单
char *deliveriman_finish(const char buf[128])
{
    printf("%s:\n", buf);
    //对订单数据库进行操作
    //打开数据库
    sqlite3 *db = NULL;
    int res = sqlite3_open("./delivery_system.db", &db);
    if (res != SQLITE_OK)
    {
        perror("sqlite3_open error");
        return "error";
    }
    printf("sqlite3_open success\n");
    //先确认该订单是不是待接单订单
    //为sqlite3_get_table做参数准备
    char **buff = NULL;        //字符串指针用于获取数据库中内容
    char *errmsg_check = NULL; //用于获取错误
    int h = 0;                 //
    int w = 0;                 //
    //写入的sql语句
    char cmd[128] = {0};
    sprintf(cmd, "select * from %s", "orders");
    //对数据库进行操作
    if (sqlite3_get_table(db, cmd, &buff, &h, &w, &errmsg_check) != SQLITE_OK)
    {
        perror("sqlite3_exec error");
        return "error";
    }
    char *num = "";
    char *state = "";
    for (int i = 1; i < h + 1; i++)
    {
        num = (buff + (w * i))[0];
        printf("%-12s\n", num);
        if(strcmp(num,buf)==0)
        {
            state = (buff+(w*i))[1];
            printf("%-12s\n",state);
            if(strcmp(state,"1")!=0)
            {
                return "error";
            }
        }
    }
    //对某订单表单中的某条数据进行修改
    //准备sql语句
    char sql[128] = "";
    snprintf(sql, sizeof(sql), "update orders set state=2 where num=%s", buf);
    //执行sql语句
    char *errmsg = NULL; //用于接收错误信息
    //执行sql语句
    if (sqlite3_exec(db, sql, NULL, NULL, &errmsg) != SQLITE_OK)
    {
        printf("Stu create error:%s\n", errmsg);
        //释放errmsg空间
        sqlite3_free(errmsg);
        return "error";
    }
    printf("完成订单成功\n");
    return "success";
}

//事件12：检查是否存在这个餐厅表单
char *trader_cunzai(const char buf[128])
{
    //对数据库进行操作
    //打开数据库
    sqlite3 *db = NULL;
    int res = sqlite3_open("./delivery_system.db", &db);
    if (res != SQLITE_OK)
    {
        perror("sqlite3_open error");
        return "error";
    }
    printf("sqlite3_open success\n");
    //在对应的店铺表单中查找该菜品价格
    //为sqlite3_get_table做参数准备
    char **buff = NULL;        //字符串指针用于获取数据库中内容
    char *errmsg_check = NULL; //用于获取错误
    int h = 0;                 //
    int w = 0;                 //
    //写入的sql语句
    char sql[128] = {0};
    sprintf(sql, "select * from %s", buf);
        //执行sql语句
    char *errmsg = NULL; //用于接收错误信息
    //执行sql语句
    if (sqlite3_exec(db, sql, NULL, NULL, &errmsg) != SQLITE_OK)
    {
        printf("Stu create error:%s\n", errmsg);
        //释放errmsg空间
        sqlite3_free(errmsg);
        return "error";
    }
    return "success";
}

//事件13：管理员查看所有用户信息
int users_check(char *namesum[20],char *accountsum[20],char *passwordsum[20])
{
    //打开数据库
    sqlite3 *db = NULL;
    int res = sqlite3_open("./delivery_system.db", &db);
    if (res != SQLITE_OK)
    {
        perror("sqlite3_open error");
        return -1;
    }
    printf("sqlite3_open success\n");
    //为sqlite3_get_table做参数准备
    char **buff = NULL;  //字符串指针用于获取数据库中内容
    char *errmsg = NULL; //用于获取错误
    int h = 0;           //
    int w = 0;           //
    //写入的sql语句
    char cmd[128] = {0};
    sprintf(cmd, "select * from %s", "users");
    //对数据库进行操作
    if (sqlite3_get_table(db, cmd, &buff, &h, &w, &errmsg) != SQLITE_OK)
    {
        perror("sqlite3_exec error");
        return -1;
    }
    int k = 0;
    for (int i = 1; i < h + 1; i++)
    {
        namesum[k] = (buff + (w * i))[0];
        accountsum[k] = (buff + (w * i))[1];
        passwordsum[k] = (buff + (w * i))[2];
        k++;
    }
    return k;
}
