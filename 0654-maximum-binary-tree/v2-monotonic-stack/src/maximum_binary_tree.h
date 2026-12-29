#ifndef MAXIMUM_BINARY_TREE_H
#define MAXIMUM_BINARY_TREE_H

#include "tree_node.h"

/*
 * The largest number becomes the root; the numbers before and behind it form its subtrees in the same way. All numbers are
 * different. The caller frees the tree.
 */
TreeNode *construct_maximum_binary_tree(const int *nums, int n);

#endif
