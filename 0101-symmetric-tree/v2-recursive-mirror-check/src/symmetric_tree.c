#include "symmetric_tree.h"

#include <stdbool.h>

#include "tree_node.h"

static bool mirror(const TreeNode *a, const TreeNode *b) {
    if (!a || !b) return a == b;
    return a->val == b->val && mirror(a->left, b->right) && mirror(a->right, b->left);
}

bool is_symmetric(const TreeNode *root) {
    return !root || mirror(root->left, root->right);
}
