#ifndef DISTRIBUTE_COINS_H
#define DISTRIBUTE_COINS_H

#include "tree_node.h"

/* The n nodes hold n coins in total. Returns the fewest moves of a coin along an edge until each node has one coin. */
int distribute_coins(const TreeNode *root);

#endif
