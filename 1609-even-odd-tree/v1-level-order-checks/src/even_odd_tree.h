#ifndef EVEN_ODD_TREE_H
#define EVEN_ODD_TREE_H

#include <stdbool.h>

#include "tree_node.h"

/*
 * Counting levels from 0, even levels must hold odd values that rise from left to right, and odd levels even values that
 * fall. Returns whether this is so.
 */
bool is_even_odd_tree(const TreeNode *root);

#endif
