#ifndef ZIGZAG_LEVEL_ORDER_H
#define ZIGZAG_LEVEL_ORDER_H

#include "tree_node.h"
#include "vec.h"

/* Returns the values of every level, alternately from left to right and from right to left. The caller frees them. */
Vec2 zigzag_level_order(const TreeNode *root);

#endif
