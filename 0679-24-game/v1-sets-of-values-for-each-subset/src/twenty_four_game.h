#ifndef TWENTY_FOUR_GAME_H
#define TWENTY_FOUR_GAME_H

#include <stdbool.h>

/* Returns whether the four cards (1 to 9) give 24 with +, -, *, / and parentheses, each card used once. */
bool judge_point24(const int cards[4]);

#endif
