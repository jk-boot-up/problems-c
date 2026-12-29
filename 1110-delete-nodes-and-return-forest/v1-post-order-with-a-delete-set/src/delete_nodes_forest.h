#ifndef DELETE_NODES_FOREST_H
#define DELETE_NODES_FOREST_H

#include "tree_node.h"

/*
 * Removes the nodes with the count values in to_delete from a tree with different values and releases them. Writes the roots
 * of the remaining trees to roots, which has room for one per node, and returns their number. The caller frees the trees.
 */
int del_nodes(TreeNode *root, const int *to_delete, int count, TreeNode **roots);

#endif
