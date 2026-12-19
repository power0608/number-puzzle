#include "game.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void init_game(GameState* game, int size) {
    game->size = size;
    game->moves = 0;
    game->is_paused = false;
    game->start_time = time(NULL);

    int n = size * size;
    int* arr = (int*)malloc(n * sizeof(int));
    if (!arr) return;

    for (int i = 0; i < n - 1; i++) {
        arr[i] = i + 1;
    }
    arr[n - 1] = 0;

    srand((unsigned int)time(NULL));
    do {
        for (int i = n - 1; i > 0; i--) {
            int j = rand() % (i + 1);
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }

        for (int i = 0; i < n - 1; i++) {
            game->board[i / size][i % size] = i + 1;
        }
        game->board[size - 1][size - 1] = 0;
    } while (!is_solvable(arr, size));

    int k = 0;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            game->board[i][j] = arr[k++];
        }
    }

    free(arr);
}

bool is_solvable(int* arr, int size) {
    int inversions = 0;
    int n = size * size;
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

void shuffle_board(int size) {
    int n = size * size;
    int* arr = (int*)malloc(n * sizeof(int));
    if (!arr) return;

    for (int i = 0; i < n - 1; i++) {
        arr[i] = i + 1;
    }
    arr[n - 1] = 0;

    srand((unsigned int)time(NULL));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }

    while (!is_solvable(arr, size)) {
        int i = rand() % (size * size);
        int j = rand() % (size * size);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }

    free(arr);
}

bool move_tile(GameState* game, char direction) {
    int size = game->size;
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

    int new_x = blank_x;
    int new_y = blank_y;

    switch (direction) {
        case 'w': case 'W': case 72: new_y--; break;
        case 's': case 'S': case 80: new_y++; break;
        case 'a': case 'A': case 75: new_x--; break;
        case 'd': case 'D': case 77: new_x++; break;
    }

    if (new_x < 0 || new_x >= size || new_y < 0 || new_y >= size) {
        return false;
    }

    game->board[blank_y][blank_x] = game->board[new_y][new_x];
    game->board[new_y][new_x] = 0;
    game->moves++;

    return true;
}

bool check_win(const GameState* game) {
    int size = game->size;
    int expected = 1;

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (i == size - 1 && j == size - 1) {
                return game->board[i][j] == 0;
            }
            if (game->board[i][j] != expected) {
                return false;
            }
            expected++;
        }
    }

    return true;
}

void reset_game(GameState* game) {
    init_game(game, game->size);
}