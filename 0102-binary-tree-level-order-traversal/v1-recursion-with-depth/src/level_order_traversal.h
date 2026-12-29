#ifndef LEVEL_ORDER_TRAVERSAL_H
#define LEVEL_ORDER_TRAVERSAL_H

#include "tree_node.h"
#include "vec.h"

/* Returns the values of every level, from left to right. The caller frees them. */
Vec2 level_order(const TreeNode *root);

#endif
