# N04：非阻塞 I/O 与 epoll

冻结的单线程多连接 Echo 版本。[server.cpp](server.cpp) 用非阻塞 socket 和 epoll ET 接入、读取多个连接，accept/read 循环处理到 EAGAIN 后回到事件调度。[util.cpp](util.cpp) 新增 set_nonblocking；[client.cpp](client.cpp) 仍使用阻塞式交互与累计收发。

环境：Linux 或 WSL Ubuntu、C++20 编译器、CMake 3.20 及以上，无第三方依赖。在本快照目录执行：

```bash
cmake -S . -B ../../build-history-n04 -DCMAKE_BUILD_TYPE=Debug
cmake --build ../../build-history-n04 -j2
```

两个或更多终端均以本快照目录为工作目录：

```bash
# 终端一
../../build-history-n04/echo_server
# 其他终端，各启动一个客户端
../../build-history-n04/echo_client
```

地址固定为 `127.0.0.1:18080`，同一时间只运行一个版本的服务端。客户端输入 hello 等短单词，回车后应显示回显；一个客户端等待输入或退出，不妨碍其他客户端继续通信。用 Ctrl+C 分别结束客户端和服务端。

仅用于本机受控短单词实验（不超过 64 个 ASCII 字节）：scanf 未限制输入长度，不接受超长或不可信输入，也未处理标准输入 EOF。send_all 遇到发送 EAGAIN 仍会结束整个进程；未实现待发送缓冲区、背压、完整事件异常处理或优雅停机。epoll_wait 被信号中断也会导致退出。

构建只使用本目录文件，不依赖主工程。源码来源、阶段取舍与验证结果见 [N04 任务记录](../../docs/tasks/N04.md)。
