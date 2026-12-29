#ifndef TREE_DIRECTIONS_H
#define TREE_DIRECTIONS_H

#include "tree_node.h"

/*
 * Returns the shortest way between the nodes with two values (all are different): 'U' goes to the parent, 'L' and 'R' to the
 * children. The caller frees the result.
 */
char *get_directions(const TreeNode *root, int start_value, int dest_value);

#endif
