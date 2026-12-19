# 数字华容道游戏 - 代码实现说明

## 1. 实现概述

### 1.1 项目结构
本项目采用单文件实现，所有代码集中在main.c中，便于编译和分发。

### 1.2 编译要求
- 标准C89/C99兼容
- Windows控制台API（仅用于界面美化，可选）
- 无外部依赖库

## 2. 核心算法说明

### 2.1 Fisher-Yates洗牌算法
本项目使用Fisher-Yates算法打乱棋盘，确保每个排列出现的概率相等：

```c
for (int i = n - 1; i > 0; i--) {
    int j = rand() % (i + 1);
    int temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}
```

**特点**:
- 时间复杂度: O(n)
- 空间复杂度: O(1)
- 每个排列概率相等

### 2.2 奇偶棋盘可解性判定

**奇数阶棋盘规则**:
逆序数必须为偶数

**偶数阶棋盘规则**:
逆序数 + 空白格从底边计的行数 必须为奇数

```c
bool is_solvable(int* arr, int size) {
    int inversions = 0;
    int blank_row = size;

    for (int i = 0; i < n - 1; i++) {
        if (arr[i] == 0) {
            blank_row = i / size;
            continue;
        }
        for (int j = i + 1; j < n; j++) {
            if (arr[j] != 0 && arr[i] > arr[j]) {
                inversions++;
            }
        }
    }

    if (size % 2 == 1) {
        return inversions % 2 == 0;
    } else {
        int blank_from_bottom = size - blank_row;
        return (inversions + blank_from_bottom) % 2 == 1;
    }
}
```

## 3. 关键函数实现

### 3.1 move_tile实现
```c
bool move_tile(GameState* game, char direction) {
    // 1. 找到空白格位置
    int blank_x = -1, blank_y = -1;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (game->board[i][j] == 0) {
                blank_y = i;
                blank_x = j;
                break;
            }
        }
    }

    // 2. 根据方向计算新位置
    int new_x = blank_x, new_y = blank_y;
    switch (direction) {
        case 'w': case 'W': case 72: new_y--; break;
        case 's': case 'S': case 80: new_y++; break;
        case 'a': case 'A': case 75: new_x--; break;
        case 'd': case 'D': case 77: new_x++; break;
    }

    // 3. 检查边界
    if (new_x < 0 || new_x >= size || new_y < 0 || new_y >= size) {
        return false;
    }

    // 4. 交换方块
    game->board[blank_y][blank_x] = game->board[new_y][new_x];
    game->board[new_y][new_x] = 0;
    game->moves++;

    return true;
}
```

### 3.2 check_win实现
```c
bool check_win(const GameState* game) {
    int size = game->size;
    int expected = 1;

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            // 最后一个位置应该是空白
            if (i == size - 1 && j == size - 1) {
                return game->board[i][j] == 0;
            }
            // 其他位置应该依次递增
            if (game->board[i][j] != expected) {
                return false;
            }
            expected++;
        }
    }
    return true;
}
```

## 4. 代码风格与命名规范

### 4.1 命名约定
- 变量名: 小写下划线分隔 (snake_case)
  - 例: `game_state`, `moves_count`
- 结构体: 大写下划线分隔
  - 例: `GameState`, `MenuItem`
- 函数名: 小写下划线分隔
  - 例: `init_game()`, `move_tile()`
- 常量: 全大写下划线分隔
  - 例: `MAX_SIZE`, `MENU_ITEMS`

### 4.2 注释策略
- 文件头注释: 说明文件名、功能、作者、日期
- 函数注释: 说明函数功能、参数、返回值
- 复杂算法注释: 说明算法步骤

## 5. Windows控制台API使用

### 5.1 光标控制
```c
void hide_cursor() {
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
}

void gotoxy(int x, int y) {
    COORD coord = {x, y};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}
```

### 5.2 颜色控制
```c
void set_color(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}
```

## 6. 编译依赖

### 6.1 必需头文件
```c
#include <stdio.h>      // 标准输入输出
#include <stdlib.h>     // 标准库（malloc, rand, srand）
#include <stdbool.h>    // 布尔类型
#include <time.h>       // 时间函数
#include <string.h>     // 字符串函数
```

### 6.2 Windows特定头文件
```c
#include <conio.h>      // _getch, _kbhit
#include <windows.h>    // Windows API
```

## 7. 跨平台注意事项

### 7.1 Windows特有功能
以下功能为Windows特有，跨平台移植时需要条件编译：
- `gotoxy()` - 光标定位
- `set_color()` - 颜色设置
- `hide_cursor()` / `show_cursor()` - 光标显示控制

### 7.2 跨平台替代方案
```c
// 使用标准C替代方案
#include <stdio.h>

// gotoxy的替代：使用换行和回车
printf("\n\n");  // 移动到新行

// 颜色的替代：使用ASCII转义序列（支持Unix/Linux）
// 不支持Windows原生控制台
```

## 8. 已知限制

1. **窗口大小**: 需要手动调整控制台窗口大小以获得最佳显示效果
2. **编码**: 控制台编码应设置为GBK或UTF-8以正确显示中文
3. **分辨率**: 需要至少80x25的显示分辨率

## 9. 调试建议

### 9.1 打印调试信息
```c
// 添加调试打印
printf("DEBUG: blank_x=%d, blank_y=%d\n", blank_x, blank_y);
printf("DEBUG: move direction=%c\n", direction);
```

### 9.2 常见问题
| 问题 | 原因 | 解决方案 |
|------|------|----------|
| 乱码 | 编码问题 | 设置控制台编码为GBK |
| 无法退出循环 | 键盘输入处理错误 | 检查_getch返回值 |
| 存档失败 | 文件权限问题 | 以管理员运行 |