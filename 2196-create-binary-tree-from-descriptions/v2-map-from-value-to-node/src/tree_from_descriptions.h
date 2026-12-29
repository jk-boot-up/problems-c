#ifndef TREE_FROM_DESCRIPTIONS_H
#define TREE_FROM_DESCRIPTIONS_H

#include "tree_node.h"

/*
 * Each description {parent, child, is_left} is one edge of a binary tree with different values. Returns the tree; the caller
 * frees it.
 */
TreeNode *create_binary_tree(int (*descriptions)[3], int n);

#endif
