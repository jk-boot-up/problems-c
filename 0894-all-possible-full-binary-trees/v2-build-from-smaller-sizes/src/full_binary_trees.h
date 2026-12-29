#ifndef FULL_BINARY_TREES_H
#define FULL_BINARY_TREES_H

#include "tree_node.h"

/*
 * Returns all trees with n >= 1 nodes in which every node has 0 or 2 children, and stores their number in count; all values
 * are 0. The trees share no nodes. The caller frees the trees and the array.
 */
TreeNode **all_possible_fbt(int n, int *count);

#endif
