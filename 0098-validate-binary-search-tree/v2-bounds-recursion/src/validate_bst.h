#ifndef VALIDATE_BST_H
#define VALIDATE_BST_H

#include <stdbool.h>

#include "tree_node.h"

/* Returns whether every left subtree holds only smaller and every right subtree only larger values. */
bool is_valid_bst(const TreeNode *root);

#endif
