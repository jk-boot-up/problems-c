#ifndef MAXIMUM_SPLIT_PRODUCT_H
#define MAXIMUM_SPLIT_PRODUCT_H

#include "tree_node.h"

/*
 * Removes one edge of the tree (at least 2 nodes). Returns the largest product of the sums of both parts, modulo
 * 1,000,000,007.
 */
int max_product(const TreeNode *root);

#endif
