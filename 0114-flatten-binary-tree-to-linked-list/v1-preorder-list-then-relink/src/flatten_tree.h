#ifndef FLATTEN_TREE_H
#define FLATTEN_TREE_H

#include "tree_node.h"

/* Turns the tree into a list in preorder, linked by the right pointers; every left pointer becomes NULL. */
void flatten(TreeNode *root);

#endif
