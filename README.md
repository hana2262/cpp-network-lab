# C++ 网络编程实验

从原始 Socket 通信出发，在同一个工程中逐步实现基于 Linux Reactor 的 C++20 网络库，再通过 RPC 和实际服务验证设计。先跑通核心流程，再通过实验观察局限、分析问题并演进，不按开发天数划分版本。

## 当前成果

已完成 **N01：建立一次 TCP 连接**。服务端监听 `127.0.0.1:18080`，接入一个客户端后打印监听 fd 和连接 fd；客户端连接成功后打印提示，两端关闭资源并退出。

在 WSL Ubuntu-24.04、GCC 13.3.0 下，已验证正常连接、连接被拒绝、端口占用和 `accept` 阻塞行为，并审查 fd 关闭路径。具体环境、结果及未覆盖的失败分支见 [N01 成果说明](docs/tasks/N01.md)。

N01 只建立连接，不收发应用数据。事件循环、协程、多线程与 RPC 属于后续目标，见 [开发路线](docs/roadmap.md)。

已完成 [N02：Echo Server 与循环收发](docs/tasks/N02.md)：同一连接上的三轮收发与回显展示通过实际联调、学习者双终端观察和必要理解核验。已完成 [N03：字节流、半关闭与首次轻量重构](docs/tasks/N03.md)：通过辅助实验理解通信边界与单连接阻塞局限，提取 errif 与 send_all，两端保持多轮回显。当前主工程与 N03 快照一致，已有部分读写与 SIGPIPE 处理，允许用 Ctrl+C 结束。尚无持续维护的自动化测试或 CI。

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

客户端连接后依次输入 hello、network、cpp，每次回车后应显示相同文本的回显，服务端显示接收字节数。三轮复用同一连接；没有新输入时，两端等待。最后在客户端终端按 Ctrl+C，服务端读到 EOF 后退出。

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
│   └── N03/                 字节流实验与公共工具提取
└── docs/
    ├── tasks/               任务与成果说明
    ├── roadmap.md           开发路线
    └── references.md        参考来源与取舍
```

`src/` 持续演进；`HISTORY/` 保存后不参与常规功能修改。根工程默认只构建当前实现，历史版本的功能与独立构建命令见 [N01 快照](HISTORY/N01/README.md)、[N02 快照](HISTORY/N02/README.md) 和 [N03 快照](HISTORY/N03/README.md)，详细学习与验证记录见对应任务页。`exercises/` 仅在需要独立知识实验时创建。Git 保存连续变更，快照用于对照阶段演进。

## 参考与协作

路线与设计参考 Airi、muduo 等项目，具体来源和取舍见 [参考项目](docs/references.md)。参考项目不是工程依赖。

学习者主导核心代码实现；AI 助手参与知识引导、审查、必要骨架与实验辅助，具体分工见各任务成果说明。本地协作规则和个人学习记录不随仓库发布。

当前尚未选择许可证，也没有发布版本。
