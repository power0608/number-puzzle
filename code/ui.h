#ifndef UI_H
#define UI_H

#include <stdbool.h>
#include "game.h"

void clear_screen(void);
void gotoxy(int x, int y);
void hide_cursor(void);
void show_cursor(void);
void set_color(int color);
void print_centered(const char* text, int y);
void set_console_encoding(void);
void init_input(void);
void restore_input(void);
int get_key(void);
int get_key_nonblock(void);

void draw_header(void);
void draw_footer(void);
void draw_menu(const char* items[], int count, int selected);
int get_menu_selection(const char* items[], int count);
void draw_board(const GameState* game);
void show_game_info(const GameState* game);
void draw_game_controls(void);
void show_help(void);

void pause_game(GameState* game);

#endif