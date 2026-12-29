#ifndef COUSINS_IN_TREE_H
#define COUSINS_IN_TREE_H

#include <stdbool.h>

#include "tree_node.h"

/*
 * Returns whether the nodes with the values x and y have the same depth but different parents. All values are different.
 */
bool is_cousins(const TreeNode *root, int x, int y);

#endif
