#ifndef TREE_INFECTION_TIME_H
#define TREE_INFECTION_TIME_H

#include "tree_node.h"

/*
 * An infection starts at the node with the value start (all values are different) and spreads to parents and children, one
 * edge per minute. Returns the minutes until the whole tree is infected.
 */
int amount_of_time(const TreeNode *root, int start);

#endif
