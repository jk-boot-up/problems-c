#include "path_sum_iii.h"

#include "tree_node.h"

/* Paths that begin at this node and have the sum left. */
static int from(const TreeNode *node, long long left) {
    if (!node) return 0;
    left -= node->val;
    return (left == 0) + from(node->left, left) + from(node->right, left);
}

int path_sum(const TreeNode *root, int target_sum) {
    if (!root) return 0;
    return from(root, target_sum) + path_sum(root->left, target_sum) + path_sum(root->right, target_sum);
}
