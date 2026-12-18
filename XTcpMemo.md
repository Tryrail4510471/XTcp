Epoll io多路复用机制 

设置非阻塞
lunux： fcntl(sock, F_SETFL, flags);
windows: ioctlsocket(sock, FIONBIO, &ul);

测试工具：
用ab命令启动10个线程发送1000个请求
apt-get install apache2
ab -n 1000 -c 10 http://10.0.0.152:8088/

目前http协议
http2占比50%
http3 占比25%
http1.1 占用25%
http1.0 是短连接，http1.1支持长连接

学习目标
- 请求行、请求头、请求体的解析。
- Content-Length 和 Transfer-Encoding: chunked。
- Keep-Alive 长连接。
- TCP 粘包、拆包。
- 半包和不完整请求的处理。
- HTTP 状态机。
- 非阻塞 Socket 与 epoll 的配合。

学习路线
第一阶段：完成现有项目
必须完成

- HTTP/1.0、HTTP/1.1 基本解析。
- GET、POST 请求。
- HTTP Keep-Alive。
- 静态资源响应。
- epoll 非阻塞 I/O。
- UDP Server 基本收发。
第二阶段：完善服务器设计
重点投入

- Reactor 事件驱动模型。
- 线程池与 I/O 线程分离。
- 定时器与连接超时管理。
- HTTP 粘包、半包处理。
- 内存池与缓冲区管理。
- 日志系统和异常处理。
第三阶段：现代网络技术
选择性学习

- HTTP/2 核心机制。
- TLS 握手与 HTTPS。
- WebSocket。
- RPC 框架。
- FastCGI 原理。
第四阶段：生产级网络框架
进阶

- Muduo 网络库源码。
- Boost.Asio。
- gRPC。
- io_uring。