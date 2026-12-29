#ifndef MAXIMUM_WIDTH_H
#define MAXIMUM_WIDTH_H

#include "tree_node.h"

/* Returns the largest width of a level: the places from its first to its last node, with the empty ones between them. */
int width_of_binary_tree(const TreeNode *root);

#endif
