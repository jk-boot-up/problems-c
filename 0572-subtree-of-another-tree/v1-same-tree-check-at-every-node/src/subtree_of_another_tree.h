#ifndef SUBTREE_OF_ANOTHER_TREE_H
#define SUBTREE_OF_ANOTHER_TREE_H

#include <stdbool.h>

#include "tree_node.h"

/* Returns whether some node of root and everything below it equals sub_root. */
bool is_subtree(const TreeNode *root, const TreeNode *sub_root);

#endif
