# 综合实验（实验4）

## 目录结构

| 路径 | 内容 |
| --- | --- |
| `include/Executor.hpp` | 对外接口 + `VehicleType` |
| `src/PoseHandler.hpp/.cpp` | 状态对象与原子动作（走一格、左/右转、切换加速/倒车） |
| `src/ActionGroup.hpp/.cpp` | 原子动作与动作组：一条指令 = 一串原子动作 |
| `src/VehiclePolicy.hpp/.cpp` | 车型策略表：每步格数、转向编排（前移/后移 + 旋转）、掉头编排 |
| `src/ExecutorImpl.hpp/.cpp` | 指令识别（含两字符 `TR`）与动作组执行 |
| `tests/*` | 掉头、车型扩展、36 组状态矩阵测试 |

## 构建与测试

```bash
cmake -S . -B build -DADAS_GTEST_SOURCE=<课程提供的 googletest 目录>
cmake --build build
ctest --test-dir build --output-on-failure
```

## 设计要点

- **原子动作编排**：`ActionType` 只有“前进一格 / 后退一格 / 左转 / 右转 / 切换加速 / 切换倒车”六个原子动作，
  `ActionGroup` 负责按顺序执行。指令的语义 = 动作序列，新增车型只改“怎么编排”，不改“怎么执行”。
- **车型策略表**：`ForwardSteps` 决定每步格数（普通 1/2、跑车 2/4、公交 1/2）；
  `MakeTurnPlan` 决定转向时的前移/后移格数（普通原地转、加速先走一格；跑车转向后滑行一格；
  公交必须先直行再转）。
- **倒车与加速正交**：`B`、`F` 各自取反，组合后互不干扰；倒车只影响“行驶方向”和“左右转方向”。
- **TR（需求4）**：识别两字符 `TR`，编排为“左转 → 前进一格 → 左转”，加速状态额外先前进一格；
  动作全部使用绝对方向，因此不受 `B` 影响。
