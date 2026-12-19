#include "storage.h"
#include "ui.h"
#include <stdio.h>
#include <stdbool.h>
#include <windows.h>
#include <conio.h>

void save_game(const GameState* game) {
    FILE* fp = fopen("save.dat", "wb");
    if (fp == NULL) {
        set_color(12);
        gotoxy(20, 18);
        printf("保存失败!");
        set_color(7);
        Sleep(1000);
        return;
    }

    fwrite(game, sizeof(GameState), 1, fp);
    fclose(fp);

    set_color(10);
    gotoxy(20, 18);
    printf("游戏已保存!");
    set_color(7);
    Sleep(1000);
}

bool load_game(GameState* game) {
    FILE* fp = fopen("save.dat", "rb");
    if (fp == NULL) {
        return false;
    }

    size_t result = fread(game, sizeof(GameState), 1, fp);
    fclose(fp);
    return result == 1;
}

void update_statistics(int size, int moves, bool won) {
    FILE* fp = fopen("stats.dat", "rb");
    int total_games = 0, wins = 0;
    int best_moves_3 = 0, best_moves_4 = 0, best_moves_5 = 0;

    if (fp != NULL) {
        fread(&total_games, sizeof(int), 1, fp);
        fread(&wins, sizeof(int), 1, fp);
        fread(&best_moves_3, sizeof(int), 1, fp);
        fread(&best_moves_4, sizeof(int), 1, fp);
        fread(&best_moves_5, sizeof(int), 1, fp);
        fclose(fp);
    }

    total_games++;
    if (won) wins++;

    if (size == 3 && (best_moves_3 == 0 || moves < best_moves_3)) {
        best_moves_3 = moves;
    } else if (size == 4 && (best_moves_4 == 0 || moves < best_moves_4)) {
        best_moves_4 = moves;
    } else if (size == 5 && (best_moves_5 == 0 || moves < best_moves_5)) {
        best_moves_5 = moves;
    }

    fp = fopen("stats.dat", "wb");
    if (fp != NULL) {
        fwrite(&total_games, sizeof(int), 1, fp);
        fwrite(&wins, sizeof(int), 1, fp);
        fwrite(&best_moves_3, sizeof(int), 1, fp);
        fwrite(&best_moves_4, sizeof(int), 1, fp);
        fwrite(&best_moves_5, sizeof(int), 1, fp);
        fclose(fp);
    }
}

void show_statistics(void) {
    clear_screen();
    draw_header();

    set_color(11);
    print_centered("游戏统计", 7);
    set_color(7);

    FILE* fp = fopen("stats.dat", "rb");
    int total_games = 0, wins = 0;
    int best_moves_3 = 0, best_moves_4 = 0, best_moves_5 = 0;

    if (fp != NULL) {
        fread(&total_games, sizeof(int), 1, fp);
        fread(&wins, sizeof(int), 1, fp);
        fread(&best_moves_3, sizeof(int), 1, fp);
        fread(&best_moves_4, sizeof(int), 1, fp);
        fread(&best_moves_5, sizeof(int), 1, fp);
        fclose(fp);
    }

    gotoxy(20, 10);
    printf("总游戏次数: %d", total_games);
    gotoxy(20, 12);
    printf("获胜次数: %d", wins);
    gotoxy(20, 14);
    printf("胜率: %.1f%%", total_games > 0 ? (float)wins / total_games * 100 : 0);
    gotoxy(20, 16);
    printf("3x3最佳步数: %d", best_moves_3 > 0 ? best_moves_3 : -1);
    gotoxy(20, 18);
    printf("4x4最佳步数: %d", best_moves_4 > 0 ? best_moves_4 : -1);
    gotoxy(20, 20);
    printf("5x5最佳步数: %d", best_moves_5 > 0 ? best_moves_5 : -1);

    set_color(8);
    print_centered("按任意键返回...", 22);
    set_color(7);
    _getch();
}