#ifndef DIVISOR_GAME_H
#define DIVISOR_GAME_H

#include <stdbool.h>

/*
 * Two players take turns: choose x with 0 < x < n that divides n, and replace n by n - x. Who cannot move loses. Returns
 * whether the first player wins if both play best.
 */
bool divisor_game(int n);

#endif
