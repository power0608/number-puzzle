#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <windows.h>
#include <conio.h>
#include "game.h"
#include "ui.h"
#include "storage.h"

#define MENU_ITEMS 6

static GameState g_game;

void select_difficulty(GameState* game);
void play_game(GameState* game);

void select_difficulty(GameState* game) {
    clear_screen();
    draw_header();

    const char* difficulties[] = {"3x3 (简单)", "4x4 (中等)", "5x5 (困难)", "返回"};

    int selected = get_menu_selection(difficulties, 4);

    if (selected == 3) {
        return;
    }

    int sizes[] = {3, 4, 5};
    init_game(game, sizes[selected]);
}

void play_game(GameState* game) {
    if (game->size == 0) {
        init_game(game, 3);
    }

    clear_screen();
    hide_cursor();
    draw_footer();
    draw_board(game);
    show_game_info(game);
    draw_game_controls();

    int key;
    while (1) {
        if (game->is_paused) {
            pause_game(game);
            if (game->is_paused == false) {
                return;
            }
            continue;
        }

        key = get_key();

        if (key == 'w') {
            move_tile(game, 'w');
        } else if (key == 's') {
            move_tile(game, 's');
        } else if (key == 'a') {
            move_tile(game, 'a');
        } else if (key == 'd') {
            move_tile(game, 'd');
        } else if (key == 72) {
            move_tile(game, 72);
        } else if (key == 80) {
            move_tile(game, 80);
        } else if (key == 75) {
            move_tile(game, 75);
        } else if (key == 77) {
            move_tile(game, 77);
        } else if (key == 'p') {
            game->is_paused = true;
            pause_game(game);
            if (game->is_paused == false) {
                return;
            }
            clear_screen();
            draw_footer();
            draw_board(game);
            show_game_info(game);
            draw_game_controls();
            continue;
        } else if (key == 'r') {
            reset_game(game);
        } else if (key == 'o') {
            save_game(game);
        } else if (key == 'l') {
            if (load_game(game)) {
                clear_screen();
                draw_footer();
                draw_board(game);
                show_game_info(game);
                draw_game_controls();
            }
        } else if (key == 27) {
            return;
        }

        if (check_win(game)) {
            clear_screen();
            set_color(10);
            print_centered("================================", 10);
            print_centered("       恭喜你获胜了!       ", 11);
            print_centered("================================", 12);
            set_color(14);
            gotoxy(30, 14);
            printf("总步数: %d", game->moves);
            set_color(7);
            update_statistics(game->size, game->moves, true);
            set_color(8);
            print_centered("按 R 重新开始, ESC 返回主菜单", 17);
            set_color(7);

            key = get_key();
            if (key == 'r') {
                reset_game(game);
            } else if (key == 27) {
                return;
            }
        }

        clear_screen();
        draw_footer();
        draw_board(game);
        show_game_info(game);
        draw_game_controls();
    }

    show_cursor();
}

int main(void) {
    const char* menu_items[] = {
        "开始新游戏",
        "继续游戏",
        "选择难度",
        "游戏统计",
        "游戏帮助",
        "退出游戏"
    };

    memset(&g_game, 0, sizeof(GameState));

    set_console_encoding();
    init_input();
    SetConsoleTitle("数字华容道 - Number Puzzle");
    hide_cursor();

    while (1) {
        clear_screen();
        draw_header();

        int selected = get_menu_selection(menu_items, MENU_ITEMS);

        switch (selected) {
            case 0:
                select_difficulty(&g_game);
                if (g_game.size > 0) {
                    play_game(&g_game);
                }
                break;
            case 1:
                if (load_game(&g_game)) {
                    play_game(&g_game);
                } else {
                    clear_screen();
                    draw_header();
                    set_color(12);
                    print_centered("没有找到存档!", 12);
                    set_color(7);
                    Sleep(1000);
                }
                break;
            case 2:
                select_difficulty(&g_game);
                break;
            case 3:
                show_statistics();
                break;
            case 4:
                show_help();
                break;
            case 5:
                show_cursor();
                restore_input();
                exit(0);
        }
    }

    return 0;
}