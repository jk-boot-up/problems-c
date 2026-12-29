#ifndef PATH_SUM_H
#define PATH_SUM_H

#include <stdbool.h>

#include "tree_node.h"

/* Returns whether the values on some path from the root to a leaf add up to target_sum. */
bool has_path_sum(const TreeNode *root, int target_sum);

#endif
