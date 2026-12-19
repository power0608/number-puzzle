#include "ui.h"
#include <stdio.h>
#include <string.h>
#include <windows.h>
#include <conio.h>

static HANDLE hStdin = NULL;
static DWORD originalMode = 0;

void clear_screen(void) {
    COORD coord = {0, 0};
    DWORD charsWritten;
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    GetConsoleScreenBufferInfo(hConsole, &csbi);
    DWORD consoleSize = csbi.dwSize.X * csbi.dwSize.Y;
    FillConsoleOutputCharacter(hConsole, ' ', consoleSize, coord, &charsWritten);
    FillConsoleOutputAttribute(hConsole, csbi.wAttributes, consoleSize, coord, &charsWritten);
    SetConsoleCursorPosition(hConsole, coord);
}

void set_console_encoding(void) {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
}

void init_input(void) {
    hStdin = GetStdHandle(STD_INPUT_HANDLE);
    GetConsoleMode(hStdin, &originalMode);
    SetConsoleMode(hStdin, originalMode & ~(ENABLE_LINE_INPUT | ENABLE_ECHO_INPUT | ENABLE_PROCESSED_INPUT));
    FlushConsoleInputBuffer(hStdin);
}

void restore_input(void) {
    if (hStdin && originalMode) {
        SetConsoleMode(hStdin, originalMode);
    }
}

int get_key(void) {
    INPUT_RECORD irInBuf;
    DWORD cNumRead;

    fflush(stdout);

    while (1) {
        WaitForSingleObject(hStdin, INFINITE);
        
        if (ReadConsoleInput(hStdin, &irInBuf, 1, &cNumRead) && cNumRead > 0) {
            if (irInBuf.EventType == KEY_EVENT) {
                KEY_EVENT_RECORD ker = irInBuf.Event.KeyEvent;
                if (ker.bKeyDown) {
                    WORD vk = ker.wVirtualKeyCode;
                    if (vk == 'W' || vk == 'w') return 'w';
                    if (vk == 'S' || vk == 's') return 's';
                    if (vk == 'A' || vk == 'a') return 'a';
                    if (vk == 'D' || vk == 'd') return 'd';
                    if (vk == 'P' || vk == 'p') return 'p';
                    if (vk == 'R' || vk == 'r') return 'r';
                    if (vk == 'O' || vk == 'o') return 'o';
                    if (vk == 'L' || vk == 'l') return 'l';
                    if (vk == VK_UP) return 72;
                    if (vk == VK_DOWN) return 80;
                    if (vk == VK_LEFT) return 75;
                    if (vk == VK_RIGHT) return 77;
                    if (vk == VK_ESCAPE) return 27;
                    if (vk == VK_RETURN) return 13;
                }
            }
        }
    }
    return 0;
}

int get_key_nonblock(void) {
    INPUT_RECORD irInBuf[128];
    DWORD cNumRead, numEvents;

    if (GetNumberOfConsoleInputEvents(hStdin, &numEvents) && numEvents > 0) {
        if (ReadConsoleInput(hStdin, irInBuf, 128, &cNumRead)) {
            for (DWORD i = 0; i < cNumRead; i++) {
                if (irInBuf[i].EventType == KEY_EVENT) {
                    KEY_EVENT_RECORD ker = irInBuf[i].Event.KeyEvent;
                    if (ker.bKeyDown) {
                        WORD vk = ker.wVirtualKeyCode;
                        if (vk == 'W' || vk == 'w') return 'w';
                        if (vk == 'S' || vk == 's') return 's';
                        if (vk == 'A' || vk == 'a') return 'a';
                        if (vk == 'D' || vk == 'd') return 'd';
                        if (vk == 'P' || vk == 'p') return 'p';
                        if (vk == 'R' || vk == 'r') return 'r';
                        if (vk == 'O' || vk == 'o') return 'o';
                        if (vk == 'L' || vk == 'l') return 'l';
                        if (vk == VK_UP) return 72;
                        if (vk == VK_DOWN) return 80;
                        if (vk == VK_LEFT) return 75;
                        if (vk == VK_RIGHT) return 77;
                        if (vk == VK_ESCAPE) return 27;
                        if (vk == VK_RETURN) return 13;
                    }
                }
            }
        }
    }
    return -1;
}

void gotoxy(int x, int y) {
    COORD coord = {x, y};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void hide_cursor(void) {
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
}

void show_cursor(void) {
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = TRUE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
}

void set_color(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void print_centered(const char* text, int y) {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    int columns;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    columns = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    int x = (columns - (int)strlen(text)) / 2;
    gotoxy(x, y);
    printf("%s", text);
}

void draw_header(void) {
    set_color(11);
    gotoxy(0, 1);
    print_centered("============================================", 1);
    print_centered("          数 字 华 容 道 (Number Puzzle)          ", 2);
    print_centered("============================================", 3);
    set_color(7);
}

void draw_footer(void) {
    set_color(8);
    gotoxy(0, 24);
    print_centered("ESC:返回 | WASD/方向键:移动 | R:重开 | P:暂停 | O:存档 | L:读档", 24);
    set_color(7);
}

void draw_menu(const char* items[], int count, int selected) {
    clear_screen();
    draw_header();

    int start_y = 8;
    for (int i = 0; i < count; i++) {
        gotoxy(32, start_y + i * 2);
        if (i == selected) {
            set_color(14);
            printf("  >>  %s", items[i]);
            set_color(7);
        } else {
            set_color(9);
            printf("      %s", items[i]);
            set_color(7);
        }
    }
    gotoxy(0, 20);
}

int get_menu_selection(const char* items[], int count) {
    int selected = 0;
    int key;

    while (1) {
        draw_menu(items, count, selected);
        key = get_key();

        if (key == 72 || key == 'w') {
            selected = (selected - 1 + count) % count;
        } else if (key == 80 || key == 's') {
            selected = (selected + 1) % count;
        } else if (key == 13) {
            return selected;
        }
    }
}

void draw_board(const GameState* game) {
    int size = game->size;
    int start_x = 8;
    int start_y = 6;

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            int val = game->board[i][j];
            int cell_x = start_x + j * 6;
            int cell_y = start_y + i * 2;

            gotoxy(cell_x, cell_y);
            if (val == 0) {
                set_color(8);
                printf("[    ]");
            } else {
                set_color(14);
                printf("[%4d]", val);
            }
        }
    }
    set_color(7);
    fflush(stdout);
}

void show_game_info(const GameState* game) {
    int info_x = 50;

    set_color(11);
    gotoxy(info_x, 6);
    printf("+----------------+");
    gotoxy(info_x, 7);
    printf("|    游戏信息    |");
    gotoxy(info_x, 8);
    printf("+----------------+");

    time_t elapsed = time(NULL) - game->start_time;
    int minutes = (int)(elapsed / 60);
    int seconds = (int)(elapsed % 60);

    set_color(10);
    gotoxy(info_x, 10);
    printf("步数: %d", game->moves);
    gotoxy(info_x, 12);
    printf("时间: %02d:%02d", minutes, seconds);
    gotoxy(info_x, 14);
    printf("难度: %dx%d", game->size, game->size);

    set_color(11);
    gotoxy(info_x, 17);
    printf("+----------------+");
    gotoxy(info_x, 18);
    printf("|    操作说明    |");
    gotoxy(info_x, 19);
    printf("+----------------+");

    set_color(9);
    gotoxy(info_x, 21);
    printf("W / 上箭头: 上移");
    gotoxy(info_x, 22);
    printf("S / 下箭头: 下移");
    gotoxy(info_x, 23);
    printf("A / 左箭头: 左移");
    gotoxy(info_x, 24);
    printf("D / 右箭头: 右移");

    set_color(7);
}

void draw_game_controls(void) {
    int ctrl_x = 50;

    set_color(11);
    gotoxy(ctrl_x, 26);
    printf("+----------------+");
    gotoxy(ctrl_x, 27);
    printf("|    功能按键    |");
    gotoxy(ctrl_x, 28);
    printf("+----------------+");

    set_color(8);
    gotoxy(ctrl_x, 30);
    printf("P: 暂停游戏");
    gotoxy(ctrl_x, 31);
    printf("R: 重新开始");
    gotoxy(ctrl_x, 32);
    printf("O: 保存游戏");
    gotoxy(ctrl_x, 33);
    printf("L: 加载游戏");
    gotoxy(ctrl_x, 34);
    printf("ESC: 返回菜单");

    set_color(7);
}

void pause_game(GameState* game) {
    clear_screen();
    draw_header();

    set_color(14);
    print_centered("====================", 10);
    print_centered("      游戏暂停中      ", 11);
    print_centered("====================", 12);

    set_color(9);
    print_centered("按 P 键继续游戏", 14);
    print_centered("按 ESC 键返回主菜单", 16);

    set_color(7);

    int key;
    while (1) {
        key = get_key();
        if (key == 'p') {
            game->is_paused = false;
            clear_screen();
            draw_footer();
            draw_board(game);
            show_game_info(game);
            draw_game_controls();
            return;
        } else if (key == 27) {
            game->is_paused = false;
            return;
        }
    }
}

void show_help(void) {
    clear_screen();
    draw_header();

    set_color(11);
    print_centered("数字华容道 - 游戏帮助", 6);

    set_color(10);
    gotoxy(20, 9);
    printf("【游戏目标】");
    gotoxy(20, 11);
    printf("将数字方块按顺序排列，空白格在右下角。");

    set_color(9);
    gotoxy(20, 14);
    printf("【移动操作】");
    gotoxy(20, 16);
    printf("W / 上箭头: 向上移动");
    gotoxy(20, 17);
    printf("S / 下箭头: 向下移动");
    gotoxy(20, 18);
    printf("A / 左箭头: 向左移动");
    gotoxy(20, 19);
    printf("D / 右箭头: 向右移动");

    set_color(14);
    gotoxy(20, 22);
    printf("【功能按键】");
    gotoxy(20, 24);
    printf("P: 暂停/继续游戏");
    gotoxy(20, 25);
    printf("R: 重新开始");
    gotoxy(20, 26);
    printf("O: 保存游戏");
    gotoxy(20, 27);
    printf("L: 加载游戏");
    gotoxy(20, 28);
    printf("ESC: 返回主菜单");

    set_color(8);
    print_centered("按任意键返回...", 31);
    set_color(7);
    get_key();
}