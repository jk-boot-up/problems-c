#ifndef STONE_GAME_H
#define STONE_GAME_H

#include <stdbool.h>

/*
 * Two players take turns to take the first or the last of an even number of piles; the total number of stones is odd.
 * Returns whether the first player gets more stones if both play best.
 */
bool stone_game(const int *piles, int n);

#endif
