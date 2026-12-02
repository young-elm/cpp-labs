# 实验2 面向对象编程

## 目录结构

| 路径 | 内容 |
| --- | --- |
| `include/Executor.hpp` | 公开接口（课程给定签名） |
| `src/Command.hpp` | 命令抽象接口 `ICommand` 与四个具体命令 |
| `src/ExecutorImpl.hpp/.cpp` | 执行器实现，持有位姿与加速状态，并向命令提供接收者接口 |
| `src/Executor.cpp` | 工厂实现 |
| `tests/ExecutorTest.cpp` / `tests/ExecutorFastTest.cpp` | 基础行为回归 + 需求2 加速功能测试 |

## 构建与测试

```bash
cmake -S . -B build -DADAS_GTEST_SOURCE=<课程提供的 googletest 目录>
cmake --build build
ctest --test-dir build --output-on-failure
```

## 设计要点

- **抽象接口 + 继承**：`ICommand` 定义 `DoOperate(ExecutorImpl&)`，`MoveCommand`、`TurnLeftCommand`、
  `TurnRightCommand`、`FastCommand` 各自实现，执行器只做字符到命令对象的分派。
- **命令无状态**：命令对象不保存任何数据，分派时复用 `static const` 实例，避免每条指令都构造对象。
- **接收者仍耦合**：命令依赖 `ExecutorImpl`，而 `ExecutorImpl` 又依赖 `Command.hpp` 完成分派，
  形成相互依赖。这正是实验3-1 要解决的问题（抽离 `PoseHandler`、改为表驱动）。
