#ifndef BINARY_TREE_PATHS_H
#define BINARY_TREE_PATHS_H

#include "tree_node.h"
#include "vec.h"

/* Returns the values on the way from the root to each leaf, such as "1->2->5", from the left leaf to the right one. */
StrVec binary_tree_paths(const TreeNode *root);

#endif
