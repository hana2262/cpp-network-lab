# C++ 网络编程实验

从原始 Socket 通信出发，在同一个工程中逐步实现基于 Linux Reactor 的 C++20 网络库，再通过 RPC 和实际服务验证设计。

当前完成 [N04：非阻塞 I/O 与 epoll](docs/tasks/N04.md)，服务端以单线程 ET 事件循环处理多个连接。已验证多客户端回显，并观察到发送受阻时当前错误策略会结束整个进程；尚未实现待发送缓冲区与背压控制。后续方向见 [开发路线](docs/roadmap.md)。

## 开始使用

环境：Linux 或 WSL Ubuntu，支持 C++20 的编译器，CMake 3.20 及以上。当前无第三方依赖。

在项目根目录执行：

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j2
```

在项目根目录的一个终端启动服务端：

```bash
./build/echo_server
```

再在同目录的另一个终端启动客户端：

```bash
./build/echo_client
```

客户端连接后依次输入 hello、network、cpp，每次回车后应显示相同文本的回显，服务端按实际接收长度显示内容。三轮复用同一连接；可在其他终端启动更多客户端，一个客户端等待输入时不妨碍其他客户端回显。在客户端按 Ctrl+C，服务端关闭该连接并继续服务；结束实验时在服务端按 Ctrl+C。

当前仅用于本机受控短单词实验，建议不超过 64 个 ASCII 字节。scanf 尚未限制输入长度，不接受超长或不可信输入；暂不支持空格文本和标准输入 EOF 收尾。

## 目录与职责

```text
cpp-network-lab/
├── CMakeLists.txt            构建入口
├── README.md                 项目介绍与运行入口
├── src/                     当前唯一主工程
│   ├── server.cpp
│   ├── client.cpp
│   ├── util.h
│   └── util.cpp
├── HISTORY/                 冻结的阶段源码与独立 CMakeLists.txt
│   ├── N01/                 建立一次连接
│   ├── N02/                 同一连接多轮回显
│   ├── N03/                 字节流实验与公共工具提取
│   └── N04/                 非阻塞 epoll 多连接回显
└── docs/
    ├── tasks/               任务与成果说明
    ├── roadmap.md           开发路线
    └── references.md        参考来源与取舍
```

`src/` 持续演进；`HISTORY/` 保存后不参与常规功能修改。根工程默认只构建当前实现，历史版本的功能与独立构建命令见 [N01 快照](HISTORY/N01/README.md)、[N02 快照](HISTORY/N02/README.md)、[N03 快照](HISTORY/N03/README.md) 和 [N04 快照](HISTORY/N04/README.md)，详细学习与验证记录见对应任务页。`exercises/` 仅在需要独立知识实验时创建。Git 保存连续变更，快照用于对照阶段演进。

## 参考与协作

路线与设计参考 Airi、muduo 等项目，具体来源和取舍见 [参考项目](docs/references.md)。参考项目不是工程依赖。

学习者主导核心代码实现；AI 助手参与知识引导、审查、必要骨架与实验辅助，具体分工见各任务成果说明。本地协作规则和个人学习记录不随仓库发布。

当前尚未选择许可证，也没有发布版本。
