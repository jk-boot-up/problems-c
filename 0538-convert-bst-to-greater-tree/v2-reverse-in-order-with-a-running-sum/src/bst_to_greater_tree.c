#include "bst_to_greater_tree.h"

#include "tree_node.h"

static void walk(TreeNode *node, int *sum) {
    if (!node) return;
    walk(node->right, sum);
    *sum += node->val;
    node->val = *sum;
    walk(node->left, sum);
}

TreeNode *convert_bst(TreeNode *root) {
    int sum = 0;
    walk(root, &sum);
    return root;
}
