#ifndef PATH_SUM_II_H
#define PATH_SUM_II_H

#include "tree_node.h"
#include "vec.h"

/* Returns the values on every path from the root to a leaf that adds up to target_sum. The caller frees them. */
Vec2 path_sum(const TreeNode *root, int target_sum);

#endif
