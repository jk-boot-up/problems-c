#ifndef LOWEST_COMMON_ANCESTOR_BST_H
#define LOWEST_COMMON_ANCESTOR_BST_H

#include "tree_node.h"

/* Returns the lowest node of the search tree that has both p and q in its subtree; a node is in its own subtree. */
TreeNode *lowest_common_ancestor(TreeNode *root, const TreeNode *p, const TreeNode *q);

#endif
