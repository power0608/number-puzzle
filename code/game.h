#ifndef GAME_H
#define GAME_H

#include <stdbool.h>
#include <time.h>

#define MAX_SIZE 5

typedef struct {
    int size;
    int board[MAX_SIZE][MAX_SIZE];
    int moves;
    time_t start_time;
    bool is_paused;
} GameState;

void init_game(GameState* game, int size);
bool is_solvable(int* arr, int size);
void shuffle_board(int size);
bool move_tile(GameState* game, char direction);
bool check_win(const GameState* game);
void reset_game(GameState* game);

#endif