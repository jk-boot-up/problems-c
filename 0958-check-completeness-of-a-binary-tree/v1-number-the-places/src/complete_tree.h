#ifndef COMPLETE_TREE_H
#define COMPLETE_TREE_H

#include <stdbool.h>

#include "tree_node.h"

/* Returns whether all levels of the tree are full, except the last one, which is filled from the left. */
bool is_complete_tree(const TreeNode *root);

#endif
