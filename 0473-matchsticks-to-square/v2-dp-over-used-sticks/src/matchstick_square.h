#ifndef MATCHSTICK_SQUARE_H
#define MATCHSTICK_SQUARE_H

#include <stdbool.h>

/* Returns whether the n sticks (up to 15), all of them and none broken, can form a square. */
bool makesquare(const int *matchsticks, int n);

#endif
