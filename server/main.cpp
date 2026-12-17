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
    epoll_ctl(epfd, EPOLL_CTL_ADD, server.sock, &ev);
    epoll_event events[20];         // 满20个事件后返回
    char buf[1024] = {0};
    const char *msg = "HTTP/1.1 200 OK\r\nContent-Length: 1\r\n\r\nX";   // 确认消息
    int size = strlen(msg);
    server.SetBlock(false);         // epoll多路复用：要求socket设置成非阻塞

    for (;;)
    {
        // 通过epoll的io多路复用来获取连接client对象
        int count = epoll_wait(epfd, events, 20, 500);    // 边缘检测，用epfd句柄返回最多20个事件保存到events中，超时事件设为500
        if (count <= 0 ) continue;
        for (int i = 0; i < count; i++)
        {
            if (events[i].data.fd == server.sock)   // 监听到有新的连接
            {
                for (;;)    // 需要循环调用accept获取连接，否则并发情况下会出现连接丢失的情况
                {
                    XTcp client = server.Accept();
                    if (client.sock <= 0) break;

                    ev.data.fd = client.sock;
                    ev.events = EPOLLIN | EPOLLET;
                    epoll_ctl(epfd, EPOLL_CTL_ADD, client.sock, &ev);  // 注册
                }
            }
            else                                   // 来自client的事件
            {
                XTcp client;
                client.sock = events[i].data.fd;
                client.Recv(buf, 1024);         // 接受消息
                client.Send(msg, size);
                epoll_ctl(epfd, EPOLL_CTL_DEL, client.sock, &ev);
                client.Close();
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