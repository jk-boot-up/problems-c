#include "trim_bst.h"

#include <stdlib.h>

#include "tree_node.h"

/* Releases the node and its left side; returns its right side. */
static TreeNode *keep_right(TreeNode *node) {
    TreeNode *kept = node->right;
    node->right = NULL;
    tree_free(node);
    return kept;
}

/* Releases the node and its right side; returns its left side. */
static TreeNode *keep_left(TreeNode *node) {
    TreeNode *kept = node->left;
    node->left = NULL;
    tree_free(node);
    return kept;
}

TreeNode *trim_bst(TreeNode *root, int low, int high) {
    while (root && (root->val < low || root->val > high)) root = root->val < low ? keep_right(root) : keep_left(root);
    for (TreeNode *node = root; node; node = node->left) {
        while (node->left && node->left->val < low) node->left = keep_right(node->left);
    }
    for (TreeNode *node = root; node; node = node->right) {
        while (node->right && node->right->val > high) node->right = keep_left(node->right);
    }
    return root;
}
