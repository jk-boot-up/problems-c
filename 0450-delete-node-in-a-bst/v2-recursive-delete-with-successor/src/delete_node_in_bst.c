#include "delete_node_in_bst.h"

#include <stdlib.h>

#include "tree_node.h"

TreeNode *delete_node(TreeNode *root, int key) {
    if (!root) return NULL;
    if (key < root->val) {
        root->left = delete_node(root->left, key);
    } else if (key > root->val) {
        root->right = delete_node(root->right, key);
    } else if (!root->left || !root->right) {
        TreeNode *child = root->left ? root->left : root->right;
        free(root);
        return child;
    } else {
        const TreeNode *succ = root->right;
        while (succ->left) succ = succ->left;
        root->val = succ->val;
        root->right = delete_node(root->right, succ->val);
    }
    return root;
}
