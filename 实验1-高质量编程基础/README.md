# 实验1 高质量编程基础

## 目录结构

| 路径 | 内容 |
| --- | --- |
| `include/Executor.hpp` | 公开接口：`Pose`、`Executor` 工厂与纯虚接口（不改动课程给定签名） |
| `src/Executor.cpp` | 本阶段完整实现：`ExecutorImpl` 置于匿名命名空间，只经工厂暴露 |
| `tests/ExecutorTest.cpp` | GoogleTest 用例：初始化/查询、M/L/R、批量执行、异常输入 |
| `CMakeLists.txt` | 构建与测试配置（GoogleTest 三种接入方式） |

## 构建与测试

```bash
cmake -S . -B build -DADAS_GTEST_SOURCE=<课程提供的 googletest 目录>
cmake --build build
ctest --test-dir build --output-on-failure
```

也可把 googletest 放到 `third_party/googletest`，或直接用系统已安装的 GTest。

## 实现要点

- 状态只有 `Pose` 一个成员，`Query()` 按值返回快照，调用方无法通过返回值篡改内部状态。
- 朝向用 `{'N','E','S','W'}` 的下标表示，左转 `-1`、右转 `+1` 后取模，避免 switch 四分支重复。
- 未知字符一律忽略：接口是 `noexcept`，不能抛异常，也不应改变位姿。
- 工厂用 `new (std::nothrow)`，满足 `noexcept` 约束：分配失败返回 `nullptr` 而不是终止进程。
