#ifndef BUILD_TREE_PRE_IN_H
#define BUILD_TREE_PRE_IN_H

#include "tree_node.h"

/* Builds the tree with the given traversals of n distinct values. The caller frees it. */
TreeNode *build_tree(const int *preorder, const int *inorder, int n);

#endif
