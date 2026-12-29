#ifndef SORTED_ARRAY_TO_BST_H
#define SORTED_ARRAY_TO_BST_H

#include "tree_node.h"

/* Builds a height-balanced search tree from the sorted values. The caller frees it. */
TreeNode *sorted_array_to_bst(const int *nums, int n);

#endif
