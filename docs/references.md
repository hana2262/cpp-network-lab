# 参考项目与规范来源

进入重要技术阶段前，先说明当前问题和引入理由，再交叉核对官方语义、渐进式源码与成熟设计。参考资料各有职责，不要求先读完整个仓库，也不把参考项目的阶段编号直接当作本项目日程。

| 参考 | 用途 | 何时使用 |
| --- | --- | --- |
| [Linux man-pages](https://www.kernel.org/doc/man-pages/) | 系统调用、返回值、阻塞和错误语义 | 接口存在疑问或实验现象需要解释时 |
| [Airi HISTORY](https://github.com/Airi-dynamic/Airi-Cpp-Server-Lib/tree/c4959435b90408ca49623839f3ae03acfc11c330/HISTORY) | 早期源码、独立快照与后续职责拆分 | 对照当前增量如何从已有工程长出来 |
| [30dayMakeCppServer](https://github.com/yuesong-feng/30dayMakeCppServer) | 可运行的逐阶段演进过程 | 对比简单 socket、epoll 与后续封装的动机 |
| [muduo](https://github.com/chenshuo/muduo) | Reactor、线程和连接设计 | 有相关职责或生命周期问题时 |
| [Boost.Asio](https://www.boost.org/latest/doc/html/boost_asio/overview/composition/cpp20_coroutines.html) | 成熟库使用对照 | 与自研同步比较读写、协程和取消 |
| [coasync](https://github.com/RFoe/coasync) | 协程组合与调度专题 | 已能解释自己的任务和等待操作后 |

## 已核对的演进节点

2026-11-28 阅读 Airi 的早期与后续源码，版本为 c4959435：

- [day01](https://github.com/Airi-dynamic/Airi-Cpp-Server-Lib/tree/c4959435b90408ca49623839f3ae03acfc11c330/HISTORY/day01) 建立连接；[day02](https://github.com/Airi-dynamic/Airi-Cpp-Server-Lib/tree/c4959435b90408ca49623839f3ae03acfc11c330/HISTORY/day02) 加入交互式 Echo 与 util，目录自身有 CMake 构建入口。
- [day03](https://github.com/Airi-dynamic/Airi-Cpp-Server-Lib/blob/c4959435b90408ca49623839f3ae03acfc11c330/HISTORY/day03/server.cpp) 引入非阻塞和事件循环；[day04](https://github.com/Airi-dynamic/Airi-Cpp-Server-Lib/blob/c4959435b90408ca49623839f3ae03acfc11c330/HISTORY/day04/server.cpp) 将 socket、地址和轮询职责拆出；[day06](https://github.com/Airi-dynamic/Airi-Cpp-Server-Lib/blob/c4959435b90408ca49623839f3ae03acfc11c330/HISTORY/day06/server.cpp) 的入口围绕 Server 与 EventLoop 组织。借鉴功能增长后整理职责，不强制相同类结构或引入时间。
- [30dayMakeCppServer README](https://github.com/yuesong-feng/30dayMakeCppServer/blob/main/README.md) 说明 code 中保存逐阶段可运行实现，并指向后续网络库。当前核对了说明与目录；进入相关技术前再阅读对应阶段源码，未运行或复现参考工程。

本项目 N02 聚焦同一连接的收发与展示；借鉴简单运行流程和 HISTORY 组织，不照抄早期代码的缓冲区长度、无界输入等问题，也不删除本项目已掌握的正确处理。局限在受控实验中观察，官方接口语义不以示例代码代替。

## 格式与文档依据

2026-11-26 核对以下公开内容：

- [Airi 格式配置](https://github.com/Airi-dynamic/Airi-Cpp-Server-Lib/blob/c4959435b90408ca49623839f3ae03acfc11c330/.clang-format)：LLVM 基础、四空格、禁用 Tab、100 列。本项目沿用这些设置。
- [Airi 日志规范](https://github.com/Airi-dynamic/Airi-Cpp-Server-Lib/blob/c4959435b90408ca49623839f3ae03acfc11c330/dev-log/日志模板规范.md)：保留问题背景、执行过程、验证和局限，缩减固定章节与代码摘录；HISTORY 仅保存精选源码与必要构建文件。
- [Airi 配置提交](https://github.com/Airi-dynamic/Airi-Cpp-Server-Lib/commit/c4959435b90408ca49623839f3ae03acfc11c330) 使用 chore(ide) 标明范围；[CI 提交](https://github.com/Airi-dynamic/Airi-Cpp-Server-Lib/commit/466d08400c1993aaa846e85996abad2caf9a4ab4) 使用 chore(ci)，正文分项说明依赖安装与工作流调整。本项目借鉴类型、范围和按需列出具体改动，使用“中文类型(范围)：具体变化”；本项目的验证、限制与人工审查要求不冒称来自 Airi。
- [muduo EventLoop 接口](https://github.com/chenshuo/muduo/blob/master/muduo/net/EventLoop.h)：在 loop、runInLoop、queueInLoop 等接口旁说明线程要求。采用契约靠近接口的做法；本次读取文件的 Git blob 为 c2c53d3461563a76bb6b51575854c1301d227a2e。
- [coasync 使用说明](https://github.com/RFoe/coasync/blob/c725019def0380a586c047d7ab586ba2eb68fc29/README.md)：用入门条件与代码示例介绍能力。本项目保留清晰入口，不沿用未验证的性能或平台宣传。

这些材料是设计依据，不是外部项目对本仓库的强制指令。没有运行参考仓库或复现其性能；公开实现与简历描述不一致时，以具体版本和实验为依据。代码复用保留来源及适用许可证，不把阅读参考写成复制实现。

本项目尚未选择许可证；列举参考项目不授予本项目额外使用权。
