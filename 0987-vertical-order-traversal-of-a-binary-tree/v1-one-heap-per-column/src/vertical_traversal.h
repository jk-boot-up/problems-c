#ifndef VERTICAL_TRAVERSAL_H
#define VERTICAL_TRAVERSAL_H

#include "tree_node.h"
#include "vec.h"

/*
 * The root lies in row 0 and column 0, children one row below and one column to the left or right. Returns the values of
 * each column from left to right, ordered by row and, in the same place, by value. The caller frees the result.
 */
Vec2 vertical_traversal(const TreeNode *root);

#endif
