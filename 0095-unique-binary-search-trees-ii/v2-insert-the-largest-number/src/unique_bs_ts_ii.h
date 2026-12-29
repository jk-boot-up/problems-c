#ifndef UNIQUE_BS_TS_II_H
#define UNIQUE_BS_TS_II_H

#include "tree_node.h"

/*
 * Returns all search trees with the values 1 to n (n >= 1) in an array and stores their number in count. The trees share no
 * nodes. The caller frees the trees and the array.
 */
TreeNode **generate_trees(int n, int *count);

#endif
