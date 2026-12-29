#include "lowest_common_ancestor.h"

#include "tree_node.h"

TreeNode *lowest_common_ancestor(TreeNode *root, const TreeNode *p, const TreeNode *q) {
    if (!root || root == p || root == q) return root;
    TreeNode *left = lowest_common_ancestor(root->left, p, q);
    TreeNode *right = lowest_common_ancestor(root->right, p, q);
    if (left && right) return root;
    return left ? left : right;
}
