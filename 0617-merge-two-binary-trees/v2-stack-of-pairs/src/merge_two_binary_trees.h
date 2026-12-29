#ifndef MERGE_TWO_BINARY_TREES_H
#define MERGE_TWO_BINARY_TREES_H

#include "tree_node.h"

/*
 * Lays the trees on top of each other and adds the values of nodes at the same place. Takes over both trees: the result
 * consists of their nodes, and the ones no longer needed are released.
 */
TreeNode *merge_trees(TreeNode *root1, TreeNode *root2);

#endif
