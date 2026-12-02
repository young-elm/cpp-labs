# C++程序设计 实验提交（2025080903013 任皇健）

## 一、目录结构

```
2025080903013_任皇健/
├─ 实验1-高质量编程基础/          include / src / tests / CMakeLists.txt / README.md / 代码说明.txt
├─ 实验2-面向对象编程/            include / src / tests / CMakeLists.txt / README.md / 代码说明.txt
├─ 实验3-1-面向对象编程/          include / src / tests / CMakeLists.txt / README.md / 代码说明.txt
├─ 实验3-2-面向函数式编程/        include / src / tests / CMakeLists.txt / README.md / 代码说明.txt
├─ 综合实验/                      include / src / tests / CMakeLists.txt / README.md / 代码说明.txt
└─ 实验报告/
   ├─ 实验一-高质量编程基础-实验报告.docx
   ├─ 实验二-面向对象编程-实验报告.docx
   ├─ 实验三-面向对象与面向函数式编程-实验报告.docx
   └─ 实验四-综合实战-实验报告.docx
```

四个实验对应五份代码：实验三包含 3-1（面向对象重构）与 3-2（面向函数式编程）两个阶段，
报告按实验一、二、三、四分册，其中实验三报告同时覆盖 3-1 与 3-2。

## 二、环境

| 项目 | 版本 |
| --- | --- |
| 操作系统 | Windows 11 x64 |
| 编译器 | g++ 16.2.0（MinGW-w64，C++17） |
| 构建 | CMake 3.16+，Ninja 或 Make |
| 测试 | GoogleTest（课程提供版本） |

## 三、构建与测试（每个工程独立构建）

```bash
cd 实验1-高质量编程基础
cmake -S . -B build -DADAS_GTEST_SOURCE=<课程提供的 googletest 目录>
cmake --build build
ctest --test-dir build --output-on-failure
```

`-DADAS_GTEST_SOURCE` 可省略：工程会依次尝试
`third_party/googletest`、系统安装的 `find_package(GTest)`。

## 四、验证结果

| 工程 | 用例数 | 结果 |
| --- | --- | --- |
| 实验1-高质量编程基础 | 12 | 全部通过 |
| 实验2-面向对象编程 | 15 | 全部通过 |
| 实验3-1-面向对象编程 | 14 | 全部通过 |
| 实验3-2-面向函数式编程 | 15 | 全部通过 |
| 综合实验 | 24（含 36 组矩阵数据） | 全部通过 |

合计 80 条用例全部通过，`-Wall -Wextra -Wpedantic` 下无告警。

> 说明：本机环境没有 GoogleTest 源码，运行验证使用了一份只实现 `TEST`、`EXPECT_EQ`、
> `ASSERT_NE` 等标准宏的最小测试驱动；工程中的用例代码只使用标准 GoogleTest 写法，
> 接入课程提供的 GoogleTest 后可原样编译运行。

## 五、实验报告说明

报告由课程模板 `标准实验报告模板.doc` 转换后填写，保留封面、栏目、字体与页面设置。
因当前环境无法导出旧版 `.doc`（LibreOffice Kit 不支持 docx → doc），报告以 `.docx` 交付；
如需 `.doc`，用 Word 打开后“另存为 → Word 97-2003 文档”即可。
