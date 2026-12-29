#ifndef NIM_GAME_H
#define NIM_GAME_H

#include <stdbool.h>

/* Two players take 1 to 3 of the n stones in turn; whoever takes the last one wins. Returns whether the first player can win. */
bool can_win_nim(int n);

#endif
