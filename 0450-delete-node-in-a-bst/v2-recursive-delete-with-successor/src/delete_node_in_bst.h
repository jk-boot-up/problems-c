#ifndef DELETE_NODE_IN_BST_H
#define DELETE_NODE_IN_BST_H

#include "tree_node.h"

/* Removes the node with the value key, if there is one, from the search tree, frees it and returns the root. */
TreeNode *delete_node(TreeNode *root, int key);

#endif
