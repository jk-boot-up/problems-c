#ifndef JUMP_GAME_THREE_H
#define JUMP_GAME_THREE_H

#include <stdbool.h>

/*
 * From index i, a jump leads to i + arr[i] or i - arr[i] (arr[i] >= 0). Returns whether an index with the value 0 can be
 * reached from start. The array may be changed.
 */
bool can_reach(int *arr, int n, int start);

#endif
