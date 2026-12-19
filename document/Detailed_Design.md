# 数字华容道游戏 - 详细设计文档

## 1. 模块概述

本文档详细描述每个模块的实现细节，包括数据结构定义、函数原型、算法伪代码、边界条件和错误处理。

## 2. 数据结构定义

### 2.1 游戏状态结构体
```c
#define MAX_SIZE 5

typedef struct {
    int size;                      // 棋盘大小 (3-5)
    int board[MAX_SIZE][MAX_SIZE]; // 棋盘二维数组，0表示空白
    int moves;                     // 已移动步数
    time_t start_time;             // 游戏开始时间戳
    bool is_paused;                // 是否处于暂停状态
} GameState;
```

### 2.2 菜单项结构体
```c
typedef struct {
    const char* title;             // 菜单项标题
    void (*function)(GameState*);  // 关联函数
} MenuItem;
```

### 2.3 方向枚举
```c
typedef enum {
    DIR_UP = 0,
    DIR_DOWN = 1,
    DIR_LEFT = 2,
    DIR_RIGHT = 3
} Direction;
```

## 3. 函数详细设计

### 3.1 初始化模块

#### init_game()
```c
void init_game(GameState* game, int size)
```
**功能**: 初始化指定大小的游戏棋盘

**参数**:
- game: 游戏状态指针
- size: 棋盘大小 (3/4/5)

**算法**:
1. 设置游戏尺寸
2. 重置步数为0
3. 设置非暂停状态
4. 记录开始时间
5. 生成1到size*size-1的数字序列
6. 打乱序列并检查可解性
7. 将序列填充到棋盘

**边界条件**:
- size必须在3-5之间
- 必须生成可解的局面

---

#### is_solvable()
```c
bool is_solvable(int* arr, int size)
```
**功能**: 检查给定局面是否可解

**算法**:
```
1. 初始化逆序数inversions = 0
2. 遍历数组每个元素arr[i]
3. 对于每对(i,j)，其中j > i：
   - 若arr[i]和arr[j]都不为0且arr[i] > arr[j]
   - 则inversions++
4. 找到空白格所在行blank_row
5. 计算blank_from_bottom = size - blank_row
6. 若size为奇数：返回 inversions % 2 == 0
7. 若size为偶数：返回 (inversions + blank_from_bottom) % 2 == 1
```

---

#### shuffle_board()
```c
void shuffle_board(int size)
```
**功能**: 打乱棋盘生成随机局面

**算法**:
```
1. 创建数组arr包含1到n-1，arr[n-1] = 0
2. 使用Fisher-Yates算法打乱
3. 检查是否可解
4. 若不可解，重复随机交换直到可解
```

---

### 3.2 游戏逻辑模块

#### move_tile()
```c
bool move_tile(GameState* game, char direction)
```
**功能**: 移动方块到空白位置

**参数**:
- game: 游戏状态指针
- direction: 移动方向 (w/W/s/S/a/A/d/D 或方向键码)

**返回值**: 移动成功返回true，无效移动返回false

**算法**:
```
1. 在棋盘中找到空白格位置(blank_x, blank_y)
2. 根据direction计算新位置(new_x, new_y)
3. 若new_x或new_y超出边界，返回false
4. 交换game->board[blank_y][blank_x]和game->board[new_y][new_x]
5. game->moves++
6. 返回true
```

**边界条件**:
- 空白格在边缘时，朝边缘方向的移动无效

---

#### check_win()
```c
bool check_win(const GameState* game)
```
**功能**: 检查当前局面是否满足胜利条件

**算法**:
```
1. 期望值expected = 1
2. 遍历棋盘每个位置(i,j)
3. 若不是最后一个位置：
   - 若board[i][j] != expected，返回false
   - expected++
4. 若是最后一个位置(i=size-1, j=size-1)：
   - 若board[i][j] != 0，返回false
5. 返回true
```

---

### 3.3 UI显示模块

#### draw_board()
```c
void draw_board(const GameState* game)
```
**功能**: 在控制台绘制游戏棋盘

**布局**:
```
    数字华容道 - 4x4

    +-------------+
    | 1 | 2 | 3 | 4 |
    | 5 | 6 | 7 | 8 |
    | 9 |10 |11 |12 |
    |13 |14 |15 |   |
    +-------------+
```

**实现细节**:
- 每个数字方块占用 8 字符宽度
- 使用 +---+ 边框样式
- 空白格显示为空

---

#### draw_number()
```c
void draw_number(int num, int x, int y, bool is_empty)
```
**功能**: 绘制单个数字方块

**参数**:
- num: 数字值
- x, y: 方块位置（列/行）
- is_empty: 是否为空白格

**输出示例**:
```
+---+
| 5 |
+---+
```

---

#### show_game_info()
```c
void show_game_info(const GameState* game)
```
**功能**: 显示游戏信息面板

**显示内容**:
- 步数统计
- 已用时间（分:秒格式）
- 当前难度
- 操作说明

---

### 3.4 存储模块

#### save_game()
```c
void save_game(const GameState* game)
```
**功能**: 保存游戏状态到文件

**实现**:
```c
FILE* fp = fopen("save.dat", "wb");
if (fp == NULL) {
    // 错误处理：显示保存失败
    return;
}
fwrite(game, sizeof(GameState), 1, fp);
fclose(fp);
```

**文件格式**: 二进制格式

**错误处理**:
- 文件打开失败时显示错误提示
- 写入失败时显示错误提示

---

#### load_game()
```c
bool load_game(GameState* game)
```
**功能**: 从文件加载游戏状态

**返回值**: 加载成功返回true，失败返回false

**实现**:
```c
FILE* fp = fopen("save.dat", "rb");
if (fp == NULL) {
    return false;
}
fread(game, sizeof(GameState), 1, fp);
fclose(fp);
return true;
```

**错误处理**:
- 文件不存在时返回false
- 读取失败时返回false

---

#### update_statistics()
```c
void update_statistics(int size, int moves, bool won)
```
**功能**: 更新游戏统计数据

**统计数据**:
- total_games: 总游戏次数
- wins: 获胜次数
- best_moves_X: 各难度的最佳步数

---

### 3.5 主程序模块

#### main()
```c
int main()
```
**功能**: 程序入口，显示主菜单并处理用户选择

**流程**:
```
1. 初始化控制台（设置标题、隐藏光标）
2. 初始化全局游戏状态
3. 进入主循环：
   a. 显示主菜单
   b. 获取用户选择
   c. 根据选择执行相应操作
4. 循环直到用户选择退出
5. 显示光标并返回
```

---

#### play_game()
```c
void play_game(GameState* game)
```
**功能**: 游戏主循环，处理游戏过程中的输入

**流程**:
```
1. 清屏并隐藏光标
2. 显示底部操作提示
3. 进入游戏循环：
   a. 若游戏暂停，显示暂停菜单
   b. 清屏并重绘界面
   c. 显示棋盘和信息面板
   d. 检查是否胜利
   e. 若胜利，显示胜利信息并等待输入
   f. 若非胜利，检测键盘输入
   g. 根据输入执行相应操作
   h. 延时50ms减少CPU占用
4. 显示光标
```

## 4. 边界条件处理

### 4.1 移动边界
```c
if (new_x < 0 || new_x >= size || new_y < 0 || new_y >= size) {
    return false;  // 移动超出边界
}
```

### 4.2 文件操作边界
```c
if (fp == NULL) {
    // 文件不存在或无法打开
    return false;
}
```

### 4.3 难度选择边界
```c
int sizes[] = {3, 4, 5};
// 只接受0-2的索引，超出范围视为取消
if (selected == 3) {
    return;
}
```

## 5. 错误处理策略

| 错误类型 | 处理方式 | 用户反馈 |
|----------|----------|----------|
| 文件打开失败 | 函数返回false | 显示"保存/加载失败" |
| 无效移动 | 函数返回false | 无反馈，继续等待输入 |
| 存档损坏 | 忽略损坏数据 | 显示"没有找到存档" |
| 内存分配失败 | 程序终止 | 显示错误信息 |

## 6. 模块内测试点

### 6.1 init_game测试点
- [ ] 3x3棋盘正确初始化
- [ ] 4x4棋盘正确初始化
- [ ] 5x5棋盘正确初始化
- [ ] 生成的棋盘可解

### 6.2 move_tile测试点
- [ ] 空白格在中间时四向移动
- [ ] 空白格在角落时双方向移动
- [ ] 空白格在边缘时单向移动
- [ ] 移动后步数正确增加

### 6.3 check_win测试点
- [ ] 未完成时返回false
- [ ] 3x3胜利时返回true
- [ ] 4x4胜利时返回true
- [ ] 5x5胜利时返回true

### 6.4 save/load测试点
- [ ] 正常保存和加载
- [ ] 无存档时加载返回false
- [ ] 存档损坏时正确处理