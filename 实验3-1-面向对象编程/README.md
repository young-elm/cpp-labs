# 实验3-1 面向对象编程（重构）

## 目录结构

| 路径 | 内容 |
| --- | --- |
| `include/Executor.hpp` | 对外接口（课程给定签名） |
| `src/PoseHandler.hpp/.cpp` | 抽出“位姿 + 加速/倒车状态”，成为命令的唯一接收者 |
| `src/Command.hpp/.cpp` | `ICommand` 与 `MoveCommand`/`TurnLeftCommand`/`TurnRightCommand`/`FastCommand` |
| `src/ExecutorImpl.hpp/.cpp` | 持有 `PoseHandler` 与命令表，表驱动分派 |
| `tests/ExecutorTest.cpp` | 基础行为回归 |
| `tests/ExecutorRefactorTest.cpp` | 实验2 加速行为的回归 |

## 构建与测试

```bash
cmake -S . -B build -DADAS_GTEST_SOURCE=<课程提供的 googletest 目录>
cmake --build build
ctest --test-dir build --output-on-failure
```

## 重构要点

1. **解耦**：实验2 中 `ICommand` 依赖 `ExecutorImpl`、`ExecutorImpl` 又依赖 `Command.hpp`，形成双向依赖。
   现改为 `PoseHandler` 承接全部状态，命令只依赖 `PoseHandler`，执行器只依赖命令表，依赖方向单一。
2. **表驱动**：`std::map<char, std::shared_ptr<const ICommand>>` 代替 `switch`，新增指令只需往表中登记一行，
   执行器代码不变（对扩展开放、对修改关闭）。
3. **智能指针与生命周期**：命令对象无状态且共享，`shared_ptr<const ICommand>` 保证表在首次使用时构造、
   进程结束统一释放，无手动 delete、无泄漏。
4. **保留行为**：对外接口与实验2 完全一致，全部回归测试通过。
