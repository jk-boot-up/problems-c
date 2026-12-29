#ifndef SELL_COLORED_BALLS_H
#define SELL_COLORED_BALLS_H

/*
 * A ball costs as much as there are balls of its color left (inventory[i] of each of the n colors at first). Returns the
 * largest sum for the given number of orders, modulo 1,000,000,007.
 */
int max_profit(const int *inventory, int n, int orders);

#endif
