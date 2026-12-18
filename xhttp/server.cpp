#include <stdlib.h> 
#include <thread>
#include <regex>
#include "../XTcp.h"
#include <string.h>

using namespace std;

class HttpThread
{
public:
    void Main()
    {
        char buf[10000] = {0};
        // 该线程用来接受http客户端请求
        int recvLen = client.Recv(buf, sizeof(buf)-1);
        if (recvLen <= 0) 
        {
            client.Close();
            delete this;
            return;
        }

        printf("========recv========\n%s================\n", buf);

        // 正则表达式来匹配协议
        string src = buf;
        string pattern = "^([A-Z]+) (.+) HTTP/1";
        regex r(pattern);
        smatch mas;
        regex_search(src, mas, r);
        if (mas.size() == 0)
        { 
            printf("%s failed!\n", pattern.c_str());
            Close();
            return;
        }
        string type = mas[1];
        string path = mas[2];
        if (type != "GET")
        {
            Close();
            return;
        }
        string filename = path;
        if (path == "/")
        {
            filename = "/index.html";
        }

        string filepath = "www";
        filepath += filename;
        FILE *fp = fopen(filepath.c_str(), "rb");
        if (fp == NULL)
        {
            Close();
            return;
        }
        // 读取文件大小
        fseek(fp, 0, SEEK_END); // fseek把文件指针移到末尾，用ftell计算文件大小
        int filesize = ftell(fp);
        fseek(fp, 0, 0);
        printf("file size is %d\n", filesize);

        // 回应get请求
        string rmsg = "";
        rmsg = "HTTP/1.1 200 OK\r\n";
        rmsg += "Server:XHttp\r\n";
        rmsg += "Content-Type: text/html\r\n";
        rmsg += "Content-Length: ";
        // rmsg += "10\r\n";
        char bsize[128] = {0};
        sprintf(bsize, "%d", filesize);
        rmsg += bsize;
        rmsg += "\r\n\r\n";         // http协议的结束符号
        // rmsg += "0123456789";
        // 发送消息头
        int sendSize = client.Send(rmsg.c_str(), rmsg.size());
        printf("sendsize = %d\n", sendSize);
        printf("========send========\n%s\n================\n", rmsg.c_str());
        
        // 发送正文
        for (;;)
        {
            int len = fread(buf, 1, sizeof(buf), fp);
            if (len <= 0) break;
            int re = client.Send(buf, len);
            if (re <= 0) break;
        }
        
        Close();
    } 
    void Close()
    {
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

    for (;;)
    {
        
        XTcp client = server.Accept();
        HttpThread *th = new HttpThread();
        th->client = client;
        std::thread sth(&HttpThread::Main, th);
        sth.detach();
        
    }
    server.Close();
    getchar();
    return 0;
}