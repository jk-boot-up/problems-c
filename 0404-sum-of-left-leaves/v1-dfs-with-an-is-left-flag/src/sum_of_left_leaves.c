#include "sum_of_left_leaves.h"

#include <stdbool.h>

#include "tree_node.h"

static int dfs(const TreeNode *node, bool is_left) {
    if (!node) return 0;
    if (!node->left && !node->right) return is_left ? node->val : 0;
    return dfs(node->left, true) + dfs(node->right, false);
}

int sum_of_left_leaves(const TreeNode *root) {
    return dfs(root, false);
}
