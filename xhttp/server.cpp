#include <stdlib.h> 
#include <thread>
#include <regex>
#include "../XTcp.h"
#include <string.h>
#include <iostream>

using namespace std;

class HttpThread
{
public:
    void Main()
    {
        char buf[10000] = {0};
        for (;;)    // http1.1 单次连接执行多次请求
        {
            // 该线程用来接受http客户端请求
            int recvLen = client.Recv(buf, sizeof(buf)-1);
            if (recvLen <= 0) 
            {
                Close();
                return;
            }
            buf[recvLen] = '\0';
            printf("========recv========\n%s================\n", buf);

            // 正则表达式来匹配协议
            string src = buf;
            string pattern = "^([A-Z]+) /([a-zA-Z0-9]*([.][a-zA-Z]*)?)[?]?(.*) HTTP/1";
            regex r(pattern);
            smatch mas;
            regex_search(src, mas, r);
            if (mas.size() == 0)
            { 
                printf("%s failed!\n", pattern.c_str());
                Close();
                return;
            }
            string type = mas[1];       // 解析请求类型
            string path = "/";          
            path += mas[2];             // 组装路径/path
            string filetype = mas[3];   // 文件类型.type
            string query = mas[4];       // 协议中传入的变量
            if (filetype.size() > 0)    filetype = filetype.substr(1, filetype.size()-1);   // 截取（.TYPE）中的TYPE
            printf("type:[%s]\npath:[%s]\nfiletype:[%s]\nquery:[%s]\n",
                type.c_str(),
                path.c_str(),
                filetype.c_str(),
                query.c_str());
            if (type != "GET")
            {
                printf("Not Get!!!\n");
                Close();
                return;
            }
            string filename = path;     // /index.php
            if (path == "/")
            {
                filename = "/index.html";
            }

            string filepath = "www";
            filepath += filename;

            // 判断php？
            if (filetype == "php")
            {
                string cmd = "php-cgi ";
                cmd += filepath;
                cmd += " ";                
                for (int i=0; i<query.size(); i++)
                {
                    if(query[i] == '&') query[i] = ' ';
                }
                cmd += query;
                cmd += " > ";
                filepath += ".html";
                cmd += filepath;
                cout << filepath << endl;
                // php-cgi www/index.php > www/index.php
                printf("cmd:%s\n", cmd.c_str());
                system(cmd.c_str());
            }

            FILE *fp = fopen(filepath.c_str(), "rb");
            if (fp == NULL)
            {
                printf("open file %s failed!\n", filepath.c_str());
                Close();
                return;
            }

            // 读取文件大小
            fseek(fp, 0, SEEK_END); // fseek把文件指针移到末尾，用ftell计算文件大小
            int filesize = ftell(fp);
            fseek(fp, 0, 0);
            printf("file size is %d\n", filesize);

            if (filetype == "php")
            {
                char c = 0;
                // \r\n\r\n
                int headsize = 0;
                while (fread(&c, 1, 1, fp) > 0)
                {
                    headsize++;
                    if (c=='\r')
                    {
                        fseek(fp, 3, SEEK_CUR);
                        headsize += 3;
                        break;
                    }
                }
                filesize = filesize - headsize;
            }

            // 回应get请求
            string rmsg = "";
            rmsg = "HTTP/1.1 200 OK\r\n";
            rmsg += "Server: XHttp\r\n";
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