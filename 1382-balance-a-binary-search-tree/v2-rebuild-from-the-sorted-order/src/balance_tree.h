#ifndef BALANCE_TREE_H
#define BALANCE_TREE_H

#include "tree_node.h"

/*
 * Relinks the nodes of the binary search tree so that the heights below each node differ by at most one, and returns the new
 * root.
 */
TreeNode *balance_bst(TreeNode *root);

#endif
