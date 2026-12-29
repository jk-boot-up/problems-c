#ifndef LOWEST_COMMON_ANCESTOR_H
#define LOWEST_COMMON_ANCESTOR_H

#include "tree_node.h"

/* Returns the deepest node that has both p and q below it; a node counts as below itself. */
TreeNode *lowest_common_ancestor(TreeNode *root, const TreeNode *p, const TreeNode *q);

#endif
