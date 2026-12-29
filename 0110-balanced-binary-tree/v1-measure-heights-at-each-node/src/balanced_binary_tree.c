#include "balanced_binary_tree.h"

#include <stdbool.h>
#include <stdlib.h>

#include "tree_node.h"
#include "util.h"

static int height(const TreeNode *node) {
    return node ? 1 + imax(height(node->left), height(node->right)) : 0;
}

bool is_balanced(const TreeNode *root) {
    if (!root) return true;
    if (abs(height(root->left) - height(root->right)) > 1) return false;
    return is_balanced(root->left) && is_balanced(root->right);
}
