# 数字华容道游戏 - 构建与运行说明

## 1. 概述

本文档提供数字华容道游戏的编译、构建和运行说明。

## 2. 开发环境

### 2.1 推荐的编译环境

#### Windows - GCC/MinGW
- GCC 9.0 或更高版本
- MinGW-w64 编译器套件
- 可选: Code::Blocks, VS Code 等IDE

#### Windows - MSVC
- Visual Studio 2019 或更高版本
- MSVC 编译器工具集

### 2.2 依赖项
本项目仅使用标准C库和Windows控制台API，无外部依赖：

**必需的头文件：**
```c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>
```

**Windows特定头文件：**
```c
#include <conio.h>
#include <windows.h>
```

## 3. 编译说明

### 3.1 使用GCC/MinGW编译

#### 命令行编译
```bash
cd code
gcc -o ../release/number_puzzle.exe main.c
```

#### 带调试信息的编译
```bash
gcc -g -o ../release/number_puzzle_debug.exe main.c
```

#### 优化编译
```bash
gcc -O2 -o ../release/number_puzzle.exe main.c
```

### 3.2 使用MSVC编译

#### 命令行编译
```cmd
cd code
cl /Fe:..\release\number_puzzle.exe main.c
```

#### 带调试信息的编译
```cmd
cl /Zi /Fe:..\release\number_puzzle_debug.exe main.c
```

### 3.3 使用Makefile（可选）

创建 `Makefile`：
```makefile
# 目标文件
TARGET = ../release/number_puzzle.exe
SRC = main.c

# 编译器设置
CC = gcc
CFLAGS = -Wall -O2

# 默认目标
all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

# 清理
clean:
	rm -f $(TARGET)

# 调试版本
debug: CFLAGS = -Wall -g
debug: $(TARGET)
```

编译命令：
```bash
make
```

## 4. 运行说明

### 4.1 运行编译后的程序

#### Windows命令行
```cmd
cd release
number_puzzle.exe
```

#### 直接双击运行
1. 进入release文件夹
2. 双击 `number_puzzle.exe`

### 4.2 运行环境要求
- 操作系统: Windows XP 或更高
- 控制台: 80列 × 25行 最小显示
- 内存: 至少4MB可用内存
- 磁盘空间: 约100KB

## 5. 文件结构

```
数字华容道/
├── code/
│   └── main.c           # 源代码
├── document/
│   ├── Task_Brief.md
│   ├── SRS.md
│   ├── System_Design.md
│   ├── Detailed_Design.md
│   ├── Implementation_Guide.md
│   ├── Test_Plan.md
│   ├── Test_Report.md
│   ├── User_Manual.md
│   └── Build_Instructions.md
└── release/
    └── number_puzzle.exe  # 可执行文件
```

## 6. 编译输出

编译成功后，release文件夹中会生成以下文件：

| 文件名 | 说明 | 大小（参考） |
|--------|------|--------------|
| number_puzzle.exe | 主程序可执行文件 | ~50-100KB |

## 7. 常见问题

### 7.1 编译错误：找不到conio.h
**问题**: MinGW版本不包含conio.h
**解决**: 确保使用完整的MinGW-w64发行版

### 7.2 编译错误：undefined reference
**问题**: Windows API链接失败
**解决**: 添加 `-luser32 -lkernel32` 链接参数

### 7.3 运行时中文显示乱码
**问题**: 控制台编码问题
**解决**:
```cmd
chcp 936  # 设置为GBK代码页
```
或在控制台属性中选择"使用UTF-8"

### 7.4 程序无法运行
**问题**: 缺少必要的运行时库
**解决**: 安装Visual C++ Redistributable

## 8. 清理

### 8.1 清理编译产物
```bash
# Windows
cd release
del *.exe *.obj *.o

# Linux/MinGW
rm -f number_puzzle.exe *.o
```

### 8.2 清理存档文件
```bash
# 删除保存的游戏数据
del save.dat stats.dat
```

## 9. 构建脚本

### 9.1 Windows批处理脚本 (build.bat)
```batch
@echo off
echo Building Number Puzzle...

cd code
gcc -O2 -o ../release/number_puzzle.exe main.c

if %errorlevel% == 0 (
    echo Build successful!
    echo Output: ../release/number_puzzle.exe
) else (
    echo Build failed!
)

pause
```

### 9.2 PowerShell脚本 (build.ps1)
```powershell
Write-Host "Building Number Puzzle..." -ForegroundColor Cyan

$ErrorActionPreference = "Stop"
cd code
gcc -O2 -o ../release/number_puzzle.exe main.c

if ($LASTEXITCODE -eq 0) {
    Write-Host "Build successful!" -ForegroundColor Green
    Write-Host "Output: ../release/number_puzzle.exe"
} else {
    Write-Host "Build failed!" -ForegroundColor Red
}
```

## 10. 验证构建

编译成功后，可以验证可执行文件：

```cmd
# 检查文件是否存在
dir release\number_puzzle.exe

# 运行程序
release\number_puzzle.exe
```