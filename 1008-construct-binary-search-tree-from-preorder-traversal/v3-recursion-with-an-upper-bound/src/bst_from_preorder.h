#ifndef BST_FROM_PREORDER_H
#define BST_FROM_PREORDER_H

#include "tree_node.h"

/* Builds the binary search tree with this preorder (different values, n >= 1). The caller frees it. */
TreeNode *bst_from_preorder(const int *preorder, int n);

#endif
