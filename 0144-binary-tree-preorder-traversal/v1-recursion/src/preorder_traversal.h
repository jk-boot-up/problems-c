#ifndef PREORDER_TRAVERSAL_H
#define PREORDER_TRAVERSAL_H

#include "tree_node.h"
#include "vec.h"

/* Returns the values in the order node, left subtree, right subtree. The caller frees them. */
Vec preorder_traversal(const TreeNode *root);

#endif
