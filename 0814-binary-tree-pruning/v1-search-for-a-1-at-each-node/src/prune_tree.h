#ifndef PRUNE_TREE_H
#define PRUNE_TREE_H

#include "tree_node.h"

/*
 * All values are 0 or 1. Removes and frees every subtree without a 1. Returns the root, or NULL if nothing is left. The
 * caller frees the tree.
 */
TreeNode *prune_tree(TreeNode *root);

#endif
