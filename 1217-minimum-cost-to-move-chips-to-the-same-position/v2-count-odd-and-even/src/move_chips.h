#ifndef MOVE_CHIPS_H
#define MOVE_CHIPS_H

/*
 * Moving a chip by 2 is free, moving it by 1 costs 1. position holds the places of the n chips. Returns the lowest cost to
 * bring all chips to one place.
 */
int min_cost_to_move_chips(const int *position, int n);

#endif
