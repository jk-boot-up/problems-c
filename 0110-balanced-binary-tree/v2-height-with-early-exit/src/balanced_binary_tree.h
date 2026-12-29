#ifndef BALANCED_BINARY_TREE_H
#define BALANCED_BINARY_TREE_H

#include <stdbool.h>

#include "tree_node.h"

/* Returns whether the heights of the two subtrees differ by at most 1 at every node. */
bool is_balanced(const TreeNode *root);

#endif
