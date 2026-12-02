# 实验3-2 面向函数式编程

## 目录结构

| 路径 | 内容 |
| --- | --- |
| `include/Executor.hpp` | 对外接口（课程给定签名） |
| `src/PoseHandler.hpp/.cpp` | 状态对象（沿用实验3-1 的抽离结果） |
| `src/Command.hpp/.cpp` | `std::function` 命令类型 + 5 个函数对象（重载 `operator()`） |
| `src/ExecutorImpl.hpp/.cpp` | 命令表 `std::map<char, Command>` 与分派 |
| `tests/ExecutorTest.cpp` | 基础行为回归 |
| `tests/ExecutorReverseTest.cpp` | 需求3 倒车与 B/F 组合测试 |

## 构建与测试

```bash
cmake -S . -B build -DADAS_GTEST_SOURCE=<课程提供的 googletest 目录>
cmake --build build
ctest --test-dir build --output-on-failure
```

## 设计要点

- **命令即值**：`using Command = std::function<void(PoseHandler&)>`，命令表里保存的是函数对象的值拷贝，
  与任何局部变量生命周期无关，从机制上避免“捕获了已销毁对象”的悬垂问题。
- **函数对象 + `operator()`**：`MoveCommand`、`TurnLeftCommand`、`TurnRightCommand`、`FastCommand`、
  `ReverseCommand` 都是无状态类，`operator()` 即一次状态迁移，易读、易测、易替换。
- **B 与 B/F 组合**：`B` 取反倒车状态；`Move()` 内部按倒车状态取反方向；转向在倒车状态取反方向，
  加速状态先走一格，两种状态互不影响（`BB`、`FF` 各自抵消）。
