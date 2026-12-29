#ifndef DISTANCE_K_H
#define DISTANCE_K_H

#include "tree_node.h"
#include "vec.h"

/* Returns the values of all nodes that are k steps away from target, a node of the tree, in any order. */
Vec distance_k(const TreeNode *root, const TreeNode *target, int k);

#endif
