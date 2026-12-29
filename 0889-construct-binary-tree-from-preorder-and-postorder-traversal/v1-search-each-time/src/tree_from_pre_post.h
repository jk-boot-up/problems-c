#ifndef TREE_FROM_PRE_POST_H
#define TREE_FROM_PRE_POST_H

#include "tree_node.h"

/*
 * Builds a tree with these two orders of its n different values, which are from 1 to n. If several trees fit, any of them is
 * fine. The caller frees the tree.
 */
TreeNode *construct_from_pre_post(const int *preorder, const int *postorder, int n);

#endif
