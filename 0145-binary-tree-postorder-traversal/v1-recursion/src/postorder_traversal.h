#ifndef POSTORDER_TRAVERSAL_H
#define POSTORDER_TRAVERSAL_H

#include "tree_node.h"
#include "vec.h"

/* Returns the values in the order left subtree, right subtree, node. The caller frees them. */
Vec postorder_traversal(const TreeNode *root);

#endif
