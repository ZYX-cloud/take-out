#include "ser.h"
int main(int argc, const char *argv[])
{
    //创建数据库
    create_sqlite();
    //创建服务器套接字
    int sfd = socket(AF_INET, SOCK_STREAM, 0);
    //参数1：表示ipv4的网络通信
    //参数2：表示使用的是TCP通信方式
    //参数3：表示默认使用一个协议
    if (sfd == -1)
    {
        perror("socket error");
        return -1;
    }
    printf("socket success, sfd = %d\n", sfd);

    //端口号快速重用
    int reuse = 1;
    if (setsockopt(sfd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) == -1)
    {
        perror("setsockopt error");
        return -1;
    }
    //为套接字绑定ip地址和端口号
    //填充地址信息结构体
    struct sockaddr_in sin;
    sin.sin_family = AF_INET;                //通信域
    sin.sin_port = htons(SER_PORT);          //端口号
    sin.sin_addr.s_addr = inet_addr(SER_IP); //ip地址
    //绑定工作
    if (bind(sfd, (struct sockaddr *)&sin, sizeof(sin)) == -1)
    {
        perror("bind error");
        return -1;
    }
    printf("bind success\n");

    //将套接字设置为被动监听状态
    if (listen(sfd, 128) == -1)
    {
        perror("listen error");
        return -1;
    }
    printf("listen success\n");

    //创建监视列表
    int epfd = epoll_create1(EPOLL_CLOEXEC);
    //将想要监视的描述符写入监视列表
    struct epoll_event event;                    //想要监视的描述符，监视类型等
    event.events = EPOLLIN;                      //监视描述符是否可读
    event.data.fd = sfd;                         //想要监视的描述符是sfd
    epoll_ctl(epfd, EPOLL_CTL_ADD, sfd, &event); //将描述符sfd添加进监视列表epfd中，且监视类型由event决定

    //准备一个结构体数组，用于存储激活的描述符
    int fd_count = 100;
    struct epoll_event readfds[fd_count];
    memset(readfds, 0, sizeof(readfds));

    while (1)
    {
        int signal_count = epoll_wait(epfd, readfds, fd_count, -1);
        //参数1：监听列表文件的文件描述符
        //参数2：用于存储激活的的结构体数组
        //参数3：最大监听列表数
        //参数4：:-1表示一直阻塞
        //返回值：激活的文件描述符个数

        //遍历激活的文件描述符
        for (int i = 0; i < signal_count; i++)
        {
            //获取数组中激活的描述符
            int fd = readfds[i].data.fd;

            //服务器被激活
            if (fd == sfd)
            {
                printf("有新客户端链接\n");
                int client = accept(sfd, 0, 0);
                //把接收到的客户端文件加入监听列表
                event.events = EPOLLIN;
                event.data.fd = client;
                epoll_ctl(epfd, EPOLL_CTL_ADD, client, &event);
            }

            //客户端被激活
            if (fd != sfd)
            {
                char buf[128] = "";
                int res = read(fd, buf, sizeof(buf));
                if (res == 0)
                {
                    //客户端退出
                    printf("有客户端断开链接\n");
                    epoll_ctl(epfd, EPOLL_CTL_DEL, fd, NULL);
                    close(fd); 
                    break;
                }
                //接收到客户端消息
                printf("接收到客户端消息：%s\n", buf);
                if (strcmp(buf, "1") == 0) //登录事件
                {
                    send(fd, "1", strlen("1"), 0);
                    char buf_login[128];
                    read(fd, buf_login, sizeof(buf_login));
                    printf("接收到账号密码为：%s\n", buf_login);
                    //打开数据库查找账号密码
                    //如果查找到了返回用户名，没查到返回error
                    char *buf_bace = login(buf_login);
                    printf("%s\n", buf_bace);
                    //发送用户名、error给qt客户端
                    send(fd, buf_bace, strlen(buf_bace), 0);
                }
                if (strcmp(buf, "2") == 0) //注册事件
                {
                    send(fd, "1", strlen("1"), 0);
                    char buf_enroll[128];
                    read(fd, buf_enroll, sizeof(buf_enroll));
                    printf("接收到用户名，账号，密码为：%s\n", buf_enroll);
                    //打开数据在用户数据表单中加入这行数据内容
                    char *buf_bace = enroll(buf_enroll);
                    printf("%s\n", buf_bace);
                    //添加成功返回success，添加失败，账号重复返回error，编码错误返回错误
                    send(fd, buf_bace, strlen(buf_bace), 0);
                }
                if (strcmp(buf, "3") == 0) //展示商铺到用户
                {
                    //打开数据库把所有商铺信息读取出来，发送给qt客户端
                    char *namesum[20] = {0};
                    int k = usercil_get_alltrader(namesum);
                    char str[20];
                    sprintf(str, "%d", k);
                    printf("Converted string: %s\n", str);
                    send(fd, str, strlen(str), 0);
                    for (int i = 0; i < k; i++)
                    {
                        printf("%s\n", namesum[i]);
                        send(fd, namesum[i], strlen(namesum[i]), 0);
                        usleep(50000);
                    }
                }
                if (strcmp(buf, "4") == 0) //向客户展示某店菜品
                {
                    send(fd, "1", strlen("1"), 0);
                    char buf_tradername[128];
                    read(fd, buf_tradername, sizeof(buf_tradername));
                    printf("商铺名为：%s\n", buf_tradername);
                    //打开数据库找到名为buf_tradername的表单，把所有数据读出，所有数据发送给qt客户端
                    char *namesum[20] = {0};
                    char *pricesum[20] = {0};
                    int k = usercil_order_get_allmenu(buf_tradername, namesum, pricesum);
                    char str[20];
                    sprintf(str, "%d", k);
                    printf("Converted string: %s\n", str);
                    send(fd, str, strlen(str), 0);
                    for (int i = 0; i < k; i++)
                    {
                        printf("%s\n", namesum[i]);
                        send(fd, namesum[i], strlen(namesum[i]), 0);
                        usleep(50000);
                    }
                    char buf_finish[128] = "";
                    read(fd, buf_finish, sizeof(buf_finish));
                    usleep(50000);
                    for (int i = 0; i < k; i++)
                    {
                        printf("%s\n", pricesum[i]);
                        send(fd, pricesum[i], strlen(pricesum[i]), 0);
                        usleep(50000);
                    }
                }
                if (strcmp(buf, "5") == 0) //点菜
                {
                    send(fd, "1", strlen("1"), 0);
                    char buf_menuname[128];
                    read(fd, buf_menuname, sizeof(buf_menuname));
                    printf("要点的店铺名：菜品名为：%s\n", buf_menuname);
                    //打开数据库找到名为buf_tradername的表单，把指定的菜品名相关的数据读出，数据发送给qt客户端
                    char *buf_bace = usercil_order_ordermenu(buf_menuname);
                    printf("%s\n", buf_bace);
                    send(fd, buf_bace, strlen(buf_bace), 0);
                }
                if (strcmp(buf, "6") == 0) //向店铺展示其菜品
                {
                    send(fd, "1", strlen("1"), 0);
                    char buf_tradername[128];
                    read(fd, buf_tradername, sizeof(buf_tradername));
                    printf("商铺名为：%s\n", buf_tradername);
                    //打开数据库订单表单把所有内容数据读取出来，发送给qt界面
                    //打开数据库找到名为buf_tradername的表单，把所有数据读出，所有数据发送给qt客户端
                    char *namesum[20] = {0};
                    char *pricesum[20] = {0};
                    int k = trader_get_allmenu(buf_tradername, namesum, pricesum);
                    char str[20];
                    sprintf(str, "%d", k);
                    printf("Converted string: %s\n", str);
                    send(fd, str, strlen(str), 0);
                    for (int i = 0; i < k; i++)
                    {
                        printf("%s\n", namesum[i]);
                        send(fd, namesum[i], strlen(namesum[i]), 0);
                        usleep(50000);
                    }
                    char buf_finish[128] = "";
                    read(fd, buf_finish, sizeof(buf_finish));
                    usleep(50000);
                    for (int i = 0; i < k; i++)
                    {
                        printf("%s\n", pricesum[i]);
                        send(fd, pricesum[i], strlen(pricesum[i]), 0);
                        usleep(50000);
                    }
                }
                if (strcmp(buf, "7") == 0) //上架菜品
                {
                    send(fd, "1", strlen("1"), 0);
                    char buf_addmenu[128];
                    read(fd, buf_addmenu, sizeof(buf_addmenu));
                    printf("要上架的店铺名：菜品名：菜单价为：%s\n", buf_addmenu);
                    //打开该店铺的表单，按收到的数据增加一行内容
                    char *buf_bace = trader_add_menu(buf_addmenu);
                    printf("%s\n", buf_bace);
                    send(fd, buf_bace, strlen(buf_bace), 0);
                }
                if (strcmp(buf, "8") == 0) //下架菜品
                {
                    send(fd, "1", strlen("1"), 0);
                    char buf_addmenu[128];
                    read(fd, buf_addmenu, sizeof(buf_addmenu));
                    printf("要下架的店铺名：菜品名为：%s\n", buf_addmenu);
                    //打开该店铺的表单，找到对应菜品那一行删除
                    char *buf_bace = trader_del_menu(buf_addmenu);
                    printf("%s\n", buf_bace);
                    send(fd, buf_bace, strlen(buf_bace), 0);
                }
                if (strcmp(buf, "9") == 0) //向骑手展示订单
                {
                    //打开订单表单读取所有的数据，发送给qt界面
                    char *num_t[20] ={0};
                    char *state_t[20] ={0};
                    char *name_trader_t[20] = {0};
                    char *name_menu_t[20] = {0};
                    char *price_t[20] = {0};
                    int k = deliveriman_check(num_t,state_t,name_menu_t,name_trader_t,price_t);
                    char str[20];
                    sprintf(str, "%d", k);
                    printf("Converted string: %s\n", str);
                    send(fd, str, strlen(str), 0);
                    char buf_ok[128];
                    read(fd, buf_ok, sizeof(buf_ok));
                    printf("%s\n",buf_ok);
                    for (int i = 0; i < k; i++)
                    {
                        printf("%s:%s:%s:%s:%s\n", num_t[i],state_t[i],name_trader_t[i],name_menu_t[i],price_t[i]);

                        send(fd, num_t[i], strlen(num_t[i]), 0);
                        usleep(50000);
                        send(fd, state_t[i], strlen(state_t[i]), 0);
                        usleep(50000);
                        send(fd, name_trader_t[i], strlen(name_trader_t[i]), 0);
                        usleep(50000);
                        send(fd, name_menu_t[i], strlen(name_menu_t[i]), 0);
                        usleep(50000);
                        send(fd, price_t[i], strlen(price_t[i]), 0);
                        usleep(50000);
                    }
                }
                if (strcmp(buf, "10") == 0) //骑手接单
                {
                    send(fd, "1", strlen("1"), 0);
                    char buf_recvorder[128];
                    read(fd, buf_recvorder, sizeof(buf_recvorder));
                    printf("要接收的订单编号为：%s\n", buf_recvorder);
                    char *buf_bace = deliveriman_recv(buf_recvorder);
                    printf("%s\n", buf_bace);
                    send(fd, buf_bace, strlen(buf_bace), 0);
                }
                if (strcmp(buf, "11") == 0) //骑手结单
                {
                    send(fd, "1", strlen("1"), 0);
                    char buf_finishorder[128];
                    read(fd, buf_finishorder, sizeof(buf_finishorder));
                    printf("要完成的订单编号为：%s\n", buf_finishorder);
                    char *buf_bace = deliveriman_finish(buf_finishorder);
                    printf("%s\n", buf_bace);
                    send(fd, buf_bace, strlen(buf_bace), 0);
                }
                if (strcmp(buf, "12") == 0) //检查是有该餐厅
                {
                    send(fd, "1", strlen("1"), 0);
                    char buf_trader[128];
                    read(fd, buf_trader, sizeof(buf_trader));
                    printf("要进入的餐厅为：%s\n", buf_trader);
                    char *buf_bace = trader_cunzai(buf_trader);
                    printf("%s\n", buf_bace);
                    send(fd, buf_bace, strlen(buf_bace), 0);
                }
                 if (strcmp(buf, "13") == 0) //向骑手展示订单
                {
                    char buf_tradername[128];
                    //打开订单表单读取所有的数据，发送给qt界面
                    char *namesum[20] ={0};
                    char *accountsum[20] ={0};
                    char *passwordsum[20] = {0};
                    int k = users_check(namesum,accountsum,passwordsum);
                    char str[20];
                    sprintf(str, "%d", k);
                    printf("Converted string: %s\n", str);
                    send(fd, str, strlen(str), 0);//发送
                    char buf_ok[128];
                    for (int i = 0; i < k; i++)
                    {
                        printf("%s:%s:%s\n", namesum[i],accountsum[i],passwordsum[i]);
                        send(fd, namesum[i], strlen(namesum[i]), 0);
                        usleep(50000);
                        send(fd, accountsum[i], strlen(accountsum[i]), 0);
                        usleep(50000);
                        send(fd, passwordsum[i], strlen(passwordsum[i]), 0);
                        usleep(50000);
                    }
                }
            }
        }
    }
    return 0;
}