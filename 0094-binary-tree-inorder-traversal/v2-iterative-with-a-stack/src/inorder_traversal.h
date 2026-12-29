#ifndef INORDER_TRAVERSAL_H
#define INORDER_TRAVERSAL_H

#include "tree_node.h"
#include "vec.h"

/* Returns the values in the order left subtree, node, right subtree. The caller frees them. */
Vec inorder_traversal(const TreeNode *root);

#endif
