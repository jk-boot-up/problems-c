#ifndef UNIVALUED_TREE_H
#define UNIVALUED_TREE_H

#include <stdbool.h>

#include "tree_node.h"

/* Returns whether all nodes of the tree (at least one) have the same value. */
bool is_unival_tree(const TreeNode *root);

#endif
