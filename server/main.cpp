#include <stdlib.h> 
#include <thread>
#include "../XTcp.h"
#include <string.h>

class TcpThread
{
public:
    void Main()
    {
        char buf[1024] = { 0 };
        for (;;)
        {
            int recvlen = client.Recv(buf, sizeof(buf) - 1);
            if (recvlen <= 0) break;
            buf[recvlen] = '\0';
            if (strstr(buf, "quit") != NULL)
            {
                char re[] = "quit success!\n";
                client.Send(re, strlen(re) + 1);
                break;
            }
            int sendlin = client.Send("ok\n", 4);

            printf("recv %s\n", buf);
        }
        client.Close();
        delete this;
    }

    XTcp client;
};

#include <sys/epoll.h>

int main(int argc, char **argv)
{
    unsigned short port = 8080;
    if (argc > 1)
    {
        port = atoi(argv[1]);
    }

    XTcp server;
    server.CreateSocket();
    server.Bind(port);

    // epoll多路复用 ET： 适合大量连接中只有少数活跃
    int epfd = epoll_create(256);

    //
    epoll_event ev;
    ev.data.fd = server.sock;
    ev.events = EPOLLIN | EPOLLET; //  设置边缘触发
    epoll_ctl(epfd, server.sock, &ev);
    epoll_event events[20];         // 满20个事件后返回

    for (;;)
    {
        // 通过epoll的io多路复用来获取连接client对象
        int count = epoll_wait(epfd, event, 20, 500);    // 边缘检测
        if (count <= 0 ) continue;
        for (int i = 0; i < count; i++)
        {
            if (event[i].data.fd == server.sock)
            {
                XTcp client = server.Accept();
            }
        }

        /*
        XTcp client = server.Accept();
        TcpThread *th = new TcpThread();
        th->client = client;
        std::thread sth(&TcpThread::Main, th);
        sth.detach();
        */
    }
    server.Close();
    getchar();
    return 0;
}