#ifndef COLLECT_COINS_IN_TREE_H
#define COLLECT_COINS_IN_TREE_H

/*
 * The n - 1 edges form a tree; coins[i] is 1 if node i has a coin. From any node, all coins at most two edges away can be
 * collected. Returns the fewest edges to walk (each time counts) from some node to collect all coins and come back.
 */
int collect_the_coins(const int *coins, int n, int (*edges)[2]);

#endif
