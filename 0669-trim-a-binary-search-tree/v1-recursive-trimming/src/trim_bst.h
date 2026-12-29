#ifndef TRIM_BST_H
#define TRIM_BST_H

#include "tree_node.h"

/*
 * Removes all values outside of low to high from the search tree and returns its new root. The removed nodes are released.
 */
TreeNode *trim_bst(TreeNode *root, int low, int high);

#endif
