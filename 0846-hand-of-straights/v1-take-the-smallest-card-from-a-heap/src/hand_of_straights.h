#ifndef HAND_OF_STRAIGHTS_H
#define HAND_OF_STRAIGHTS_H

#include <stdbool.h>

/* Returns whether the cards can be split into groups of group_size consecutive numbers. */
bool is_n_straight_hand(const int *hand, int n, int group_size);

#endif
