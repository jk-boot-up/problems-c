#ifndef LEAF_SIMILAR_TREES_H
#define LEAF_SIMILAR_TREES_H

#include <stdbool.h>

#include "tree_node.h"

/* Returns whether both trees have the same values in their leaves, read from left to right. */
bool leaf_similar(const TreeNode *root1, const TreeNode *root2);

#endif
