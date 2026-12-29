#ifndef BUILD_TREE_IN_POST_H
#define BUILD_TREE_IN_POST_H

#include "tree_node.h"

/* Builds the tree with the given traversals of n distinct values. The caller frees it. */
TreeNode *build_tree(const int *inorder, const int *postorder, int n);

#endif
