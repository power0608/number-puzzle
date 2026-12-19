# 数字华容道 · Number Puzzle

一款基于 **C 语言** 的 Windows 控制台数字华容道（滑块拼图）游戏。通过滑动数字方块，将它们按 1 ~ N 的顺序排列即可获胜。纯标准 C 库 + Windows 控制台 API 实现，无第三方依赖，采用模块化设计。

## 功能特性

- **三种难度**：3×3（简单）、4×4（中等）、5×5（困难）
- **键盘操作**：同时支持 WASD 与方向键
- **步数与计时**：实时统计移动步数和游戏用时
- **存档 / 读档**：随时保存进度，下次启动继续
- **最佳成绩**：自动记录各难度最佳步数及游戏统计
- **暂停 / 继续**：游戏过程中可随时暂停
- **保证可解**：乱序生成时确保棋盘一定有解

## 界面预览

```
========================================
         数字华容道 (Number Puzzle)
========================================

    数字华容道 - 4x4

    +----+----+----+----+
    |  1 |  2 |  3 |  4 |
    |  5 |  6 |  7 |  8 |
    |  9 | 10 | 11 | 12 |
    | 13 | 14 | 15 |    |
    +----+----+----+----+

    步数: 25     时间: 02:35     难度: 4x4
```

## 操作说明

主菜单：

| 按键 | 功能 |
|------|------|
| W / ↑ | 上移光标 |
| S / ↓ | 下移光标 |
| Enter | 确认选择 |
| ESC | 返回上级菜单 |

游戏中：

| 按键 | 功能 |
|------|------|
| W / A / S / D 或方向键 | 移动方块 |
| R | 重新开始 |
| P | 暂停 / 继续 |
| O | 保存游戏 |
| L | 加载游戏 |
| ESC | 返回主菜单 |

## 快速开始

### 环境要求

- 操作系统：Windows
- 编译器：GCC / MinGW-w64（推荐）或 MSVC

### 从源码构建

本项目为多文件结构，需将各模块一起编译。进入 `code` 目录后任选一种方式：

```bash
# 方式一：手动 GCC 编译
gcc -O2 -Wall -o number_puzzle.exe main.c game.c ui.c storage.c
```

```bash
# 方式二：使用 Makefile
make
```

```text
# 方式三：直接双击 code/build.bat，自动编译并复制到 release 目录
```

### 运行

```bash
release/number_puzzle.exe
```

> 若控制台中文显示乱码，先执行 `chcp 936`（GBK）或 `chcp 65001`（UTF-8）后再运行。

## 项目结构

```
number-puzzle/
├── code/                        # 源代码
│   ├── main.c                   # 程序入口与菜单导航
│   ├── game.c / game.h          # 游戏核心逻辑（移动、胜负判定、可解性）
│   ├── ui.c / ui.h              # 控制台界面渲染
│   ├── storage.c / storage.h    # 存档与成绩统计
│   ├── test.c                   # 测试程序
│   ├── Makefile                 # Make 构建脚本
│   ├── build.bat                # Windows 一键编译
│   └── run_game.bat             # 一键运行
├── document/                    # 项目文档
└── release/                     # 编译产物 number_puzzle.exe
```

## 文档

`document/` 目录下包含完整的项目文档：

- [任务书](document/Task_Brief.md)
- [需求规格说明书](document/SRS.md)
- [总体设计](document/System_Design.md)
- [详细设计](document/Detailed_Design.md)
- [代码实现说明](document/Implementation_Guide.md)
- [测试计划](document/Test_Plan.md)
- [测试报告](document/Test_Report.md)
- [用户手册](document/User_Manual.md)
- [构建说明](document/Build_Instructions.md)

## 技术栈

- 语言：C（C99）
- 平台：Windows 控制台 API（`conio.h`、`windows.h`）
- 构建：GCC / MinGW-w64、Makefile、批处理脚本
