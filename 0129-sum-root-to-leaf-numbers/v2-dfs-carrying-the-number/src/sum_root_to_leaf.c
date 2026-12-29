#include "sum_root_to_leaf.h"

#include "tree_node.h"

static int dfs(const TreeNode *n, int prefix) {
    if (!n) return 0;
    int value = prefix * 10 + n->val;
    if (!n->left && !n->right) return value;
    return dfs(n->left, value) + dfs(n->right, value);
}

int sum_numbers(const TreeNode *root) {
    return dfs(root, 0);
}
