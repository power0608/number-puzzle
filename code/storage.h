#ifndef STORAGE_H
#define STORAGE_H

#include "game.h"

void save_game(const GameState* game);
bool load_game(GameState* game);
void update_statistics(int size, int moves, bool won);
void show_statistics(void);

#endif