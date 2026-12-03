# 参考项目与规范来源

参考资料用于形成和调整工程方案。进入新阶段前，按当前功能、结构和复杂度定位 Airi HISTORY 对应及相邻阶段的实际源码，同时阅读根 README、阶段 README（若有）和相关 dev-log：README 提供功能与版本定位，日志解释技术顺序和设计动机，源码核实实际实现。三者结合，不把参考项目编号直接对应本项目任务。由助手主动核对，无需学习者先读参考仓库。

引用注明版本与实际阅读的文件，区分源码事实、本项目的取舍和未验证内容。按问题选择下列资料，相关语义有疑问时查官方说明；无需每次遍历全部参考库，微小修改可沿用已有证据。阶段决策记录留在现有任务页或对话，不另建调研报告。

| 参考 | 用途 | 何时使用 |
| --- | --- | --- |
| [Linux man-pages](https://www.kernel.org/doc/man-pages/) | 系统调用、返回值、阻塞和错误语义 | 接口存在疑问或实验现象需要解释时 |
| [Airi HISTORY](https://github.com/Airi-dynamic/Airi-Cpp-Server-Lib/tree/c4959435b90408ca49623839f3ae03acfc11c330/HISTORY) | 结合 README、dev-log 与阶段源码理解功能演进、设计动机和职责拆分 | 进入新阶段或重要工程节点前 |
| [30dayMakeCppServer](https://github.com/yuesong-feng/30dayMakeCppServer) | 可运行的逐阶段演进过程 | 对比简单 socket、epoll 与后续封装的动机 |
| [muduo](https://github.com/chenshuo/muduo) | Reactor、线程和连接设计 | 有相关职责或生命周期问题时 |
| [Boost.Asio](https://www.boost.org/latest/doc/html/boost_asio/overview/composition/cpp20_coroutines.html) | 成熟库使用对照 | 与自研同步比较读写、协程和取消 |
| [coasync](https://github.com/RFoe/coasync) | 协程组合与调度专题 | 已能解释自己的任务和等待操作后 |

## 已核对的演进节点

2026-11-28 阅读早期源码；2026-11-29 对照 Airi c4959435 的相邻阶段，并补读根 README、Day02 快照 README 与 Day02、Day03 dev-log，复核 N03 的封装顺序：

- [day01/server.cpp](https://github.com/Airi-dynamic/Airi-Cpp-Server-Lib/blob/c4959435b90408ca49623839f3ae03acfc11c330/HISTORY/day01/server.cpp) 内联重复的错误报告；[day02/server.cpp](https://github.com/Airi-dynamic/Airi-Cpp-Server-Lib/blob/c4959435b90408ca49623839f3ae03acfc11c330/HISTORY/day02/server.cpp) 和 [client.cpp](https://github.com/Airi-dynamic/Airi-Cpp-Server-Lib/blob/c4959435b90408ca49623839f3ae03acfc11c330/HISTORY/day02/client.cpp) 在加入 Echo 时采用 [util.cpp 的 errif](https://github.com/Airi-dynamic/Airi-Cpp-Server-Lib/blob/c4959435b90408ca49623839f3ae03acfc11c330/HISTORY/day02/util.cpp)。这支持先简化初始化错误处理；两端仍直接调用 write，没有本项目现有的累计发送循环。
- [day03/server.cpp](https://github.com/Airi-dynamic/Airi-Cpp-Server-Lib/blob/c4959435b90408ca49623839f3ae03acfc11c330/HISTORY/day03/server.cpp) 在非阻塞事件循环中提取 handle_read，保留 errif，读取分支开始区分中断、暂不可读和 EOF；[day04/server.cpp](https://github.com/Airi-dynamic/Airi-Cpp-Server-Lib/blob/c4959435b90408ca49623839f3ae03acfc11c330/HISTORY/day04/server.cpp) 再使用 Socket、InetAddress、Epoll 组织入口。此前已读 [day06/server.cpp](https://github.com/Airi-dynamic/Airi-Cpp-Server-Lib/blob/c4959435b90408ca49623839f3ae03acfc11c330/HISTORY/day06/server.cpp) 的 Server、EventLoop 组织方式。本次比较支持随职责增长逐步封装，不要求预先引入同样的类。
- [30dayMakeCppServer README](https://github.com/yuesong-feng/30dayMakeCppServer/blob/main/README.md) 说明 code 中保存逐阶段可运行实现，并指向后续网络库。当前核对了说明与目录；进入相关技术前再阅读对应阶段源码，未运行或复现参考工程。

本项目 N03 先用 errif 收敛已存在的报错重复，再考虑用一个阻塞 send_all 整理两端已有的累计发送循环；后者来自本工程的实际重复，不是所读 Airi 阶段规定的下一步。直接进入事件循环会叠加新模型和现有重复，提前拆出 Socket 等类则扩大本阶段设计范围，因此推荐先做小函数重构。阻塞发送完成后才返回的方式、连接出错即退出进程的策略，在后续多连接场景需要重新判断；届时以实际阻塞或连接故障实验推动变化。保留已掌握的部分读写处理，半关闭实验不重复学习，详细进度见 [N03](tasks/N03.md)。

本次补读的 [根 README](https://github.com/Airi-dynamic/Airi-Cpp-Server-Lib/blob/c4959435b90408ca49623839f3ae03acfc11c330/README.md) 区分主工程与历史快照；[Day02 日志](https://github.com/Airi-dynamic/Airi-Cpp-Server-Lib/blob/c4959435b90408ca49623839f3ae03acfc11c330/dev-log/day02-Echo循环与错误检查宏.md) 说明抽取 errif 是为了减少重复报错对主流程的干扰，[Day03 日志](https://github.com/Airi-dynamic/Airi-Cpp-Server-Lib/blob/c4959435b90408ca49623839f3ae03acfc11c330/dev-log/day03-IO多路复用.md) 从单连接阻塞引出多路复用。[Day02 快照 README](https://github.com/Airi-dynamic/Airi-Cpp-Server-Lib/blob/c4959435b90408ca49623839f3ae03acfc11c330/HISTORY/day02/README.md) 提供功能、目录和构建运行入口。本项目借鉴这种简洁入口，详细实验仍放任务页；不据日志直接采纳全部实现或性能表述。

N04 沿用上述阶段对照，从 N03 的多客户端等待实验出发，采用先 LT、再非阻塞循环接入与读取、最后 ET 的顺序。结合 Day03 的事件循环和 Day04 的职责拆分，当前保留简单函数与直接分派，不提前复制类体系。非阻塞发送受阻已通过辅助实验观察，完整待发送缓冲区留待后续演进；本阶段结果与源码归档见 [N04](tasks/N04.md)。

## 格式与文档依据

2026-11-26 核对以下公开内容：

- [Airi 格式配置](https://github.com/Airi-dynamic/Airi-Cpp-Server-Lib/blob/c4959435b90408ca49623839f3ae03acfc11c330/.clang-format)：LLVM 基础、四空格、禁用 Tab、100 列。本项目沿用这些设置。
- [Airi 日志规范](https://github.com/Airi-dynamic/Airi-Cpp-Server-Lib/blob/c4959435b90408ca49623839f3ae03acfc11c330/dev-log/日志模板规范.md)：保留问题背景、执行过程、验证和局限，缩减固定章节与代码摘录；HISTORY 保存精选源码、必要构建文件和简洁的独立使用说明。
- [Airi 配置提交](https://github.com/Airi-dynamic/Airi-Cpp-Server-Lib/commit/c4959435b90408ca49623839f3ae03acfc11c330) 使用 chore(ide) 标明范围；[CI 提交](https://github.com/Airi-dynamic/Airi-Cpp-Server-Lib/commit/466d08400c1993aaa846e85996abad2caf9a4ab4) 使用 chore(ci)，正文分项说明依赖安装与工作流调整。本项目借鉴类型、范围和按需列出具体改动，使用“中文类型(范围)：具体变化”；本项目的验证、限制与人工审查要求不冒称来自 Airi。
- [muduo EventLoop 接口](https://github.com/chenshuo/muduo/blob/master/muduo/net/EventLoop.h)：在 loop、runInLoop、queueInLoop 等接口旁说明线程要求。采用契约靠近接口的做法；本次读取文件的 Git blob 为 c2c53d3461563a76bb6b51575854c1301d227a2e。
- [coasync 使用说明](https://github.com/RFoe/coasync/blob/c725019def0380a586c047d7ab586ba2eb68fc29/README.md)：用入门条件与代码示例介绍能力。本项目保留清晰入口，不沿用未验证的性能或平台宣传。

这些材料是设计依据，不是外部项目对本仓库的强制指令。没有运行参考仓库或复现其性能；公开实现与简历描述不一致时，以具体版本和实验为依据。代码复用保留来源及适用许可证，不把阅读参考写成复制实现。

本项目尚未选择许可证；列举参考项目不授予本项目额外使用权。
