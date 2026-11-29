# N01：建立一次 TCP 连接

冻结的连接建立版本，不收发应用数据。[server.cpp](server.cpp) 监听 `127.0.0.1:18080`，接入一个客户端后打印监听与连接 fd；[client.cpp](client.cpp) 连接并打印提示，两端随后关闭资源并退出。

环境：Linux 或 WSL Ubuntu、C++20 编译器、CMake 3.20 及以上，无第三方依赖。在本快照目录执行：

```bash
cmake -S . -B ../../build-history-n01 -DCMAKE_BUILD_TYPE=Debug
cmake --build ../../build-history-n01 -j2
```

两个终端均以本快照目录为工作目录，先启动服务端，再启动客户端：

```bash
# 终端一
../../build-history-n01/connect_server
# 终端二
../../build-history-n01/connect_client
```

没有客户端时服务端等待；连接建立后两端输出并退出。本版本只接入一次，不支持回显或多客户端服务；运行前确保其他版本未占用同一端口。

构建只使用本目录文件，不依赖主工程。源码来源与详细验证见 [N01 任务记录](../../docs/tasks/N01.md)。
