# N03：字节流、半关闭与首次轻量重构

冻结的单连接阻塞式 Echo 版本。相较 N02，新增 [util.h](util.h) / [util.cpp](util.cpp)：errif 集中报告致命错误并结束进程，send_all 累计发送指定长度的数据。两端复用工具函数，保留同一连接多轮回显的行为。

[server.cpp](server.cpp) 接入一个客户端，循环读取并按实际长度回发；[client.cpp](client.cpp) 循环读取终端输入、发送、收齐并展示回显。字节流与半关闭使用辅助端实验，未在主流程中加入协议解析或 shutdown 操作。

环境：Linux 或 WSL Ubuntu、C++20 编译器、CMake 3.20 及以上，无第三方依赖。在本快照目录执行：

```bash
cmake -S . -B ../../build-history-n03 -DCMAKE_BUILD_TYPE=Debug
cmake --build ../../build-history-n03 -j2
```

两个终端均以本快照目录为工作目录，先启动服务端，再启动客户端：

```bash
# 终端一
../../build-history-n03/echo_server
# 终端二
../../build-history-n03/echo_client
```

客户端依次输入 hello、network、cpp，每次回车后应显示相同文本的回显。最后在客户端按 Ctrl+C，服务端读到 EOF 后退出。地址固定为 `127.0.0.1:18080`，运行前确保其他版本未占用同一端口。

仅用于本机受控短单词实验（不超过 64 个 ASCII 字节）。scanf 未限制输入长度，不接受超长或不可信输入；不支持含空格文本、标准输入 EOF 收尾或多客户端服务。send_all 为阻塞操作，失败时结束进程，不能原样用作非阻塞事件循环的发送方案。

构建只使用本目录文件，不依赖主工程。快照来源、详细实验与验证结果见 [N03 任务记录](../../docs/tasks/N03.md)。
