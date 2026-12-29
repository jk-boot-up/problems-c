#ifndef RIGHT_SIDE_VIEW_H
#define RIGHT_SIDE_VIEW_H

#include "tree_node.h"
#include "vec.h"

/* Returns the last value of every level, from top to bottom. The caller frees it. */
Vec right_side_view(const TreeNode *root);

#endif
