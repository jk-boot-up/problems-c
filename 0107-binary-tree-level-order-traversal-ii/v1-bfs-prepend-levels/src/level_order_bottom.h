#ifndef LEVEL_ORDER_BOTTOM_H
#define LEVEL_ORDER_BOTTOM_H

#include "tree_node.h"
#include "vec.h"

/* Returns the values of each level from left to right, the lowest level first. */
Vec2 level_order_bottom(const TreeNode *root);

#endif
