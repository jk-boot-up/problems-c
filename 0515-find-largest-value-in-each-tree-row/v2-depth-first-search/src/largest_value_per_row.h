#ifndef LARGEST_VALUE_PER_ROW_H
#define LARGEST_VALUE_PER_ROW_H

#include "tree_node.h"
#include "vec.h"

/* Returns the largest value of each level, from top to bottom. */
Vec largest_values(const TreeNode *root);

#endif
