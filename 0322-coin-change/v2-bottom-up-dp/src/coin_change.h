#ifndef COIN_CHANGE_H
#define COIN_CHANGE_H

/* Returns the fewest coins that add up to amount, each coin usable many times, or -1. */
int coin_change(const int *coins, int n, int amount);

#endif
