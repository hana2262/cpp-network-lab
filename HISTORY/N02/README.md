# N02：同一连接多轮回显

冻结的阻塞式 Echo 版本。[server.cpp](server.cpp) 接入一个客户端，循环读取并回发；[client.cpp](client.cpp) 循环读取终端输入、发送、收齐并展示回显。两端各自保留累计发送逻辑，尚未提取公共工具函数。

环境：Linux 或 WSL Ubuntu、C++20 编译器、CMake 3.20 及以上，无第三方依赖。在本快照目录执行：

```bash
cmake -S . -B ../../build-history-n02 -DCMAKE_BUILD_TYPE=Debug
cmake --build ../../build-history-n02 -j2
```

两个终端均以本快照目录为工作目录，先启动服务端，再启动客户端：

```bash
# 终端一
../../build-history-n02/echo_server
# 终端二
../../build-history-n02/echo_client
```

在客户端依次输入 hello、network、cpp，每次回车后应看到相同文本的回显；最后在客户端按 Ctrl+C，服务端读到 EOF 后退出。地址固定为 `127.0.0.1:18080`，不要同时运行其他版本的服务端。

仅用于本机受控短单词实验（不超过 64 个 ASCII 字节）：scanf 未限制输入长度，不接受超长或不可信输入；不支持含空格文本、标准输入 EOF 收尾或多客户端服务。

构建只使用本目录文件，不依赖主工程。源码来源、学习过程与详细验证见 [N02 任务记录](../../docs/tasks/N02.md)。
