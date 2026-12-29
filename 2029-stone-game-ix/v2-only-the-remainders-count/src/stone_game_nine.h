#ifndef STONE_GAME_NINE_H
#define STONE_GAME_NINE_H

#include <stdbool.h>

/*
 * Alice and Bob take turns to remove a stone, Alice first. Who makes the sum of all removed stones divisible by 3 loses; if
 * no stone is left, Bob wins. Returns whether Alice wins if both play best.
 */
bool stone_game_ix(const int *stones, int n);

#endif
