#include "trim_bst.h"

#include <stdlib.h>

#include "tree_node.h"

TreeNode *trim_bst(TreeNode *root, int low, int high) {
    if (!root) return NULL;
    if (root->val < low || root->val > high) { /* only one side can hold values to keep */
        TreeNode **side = root->val < low ? &root->right : &root->left, *kept = *side;
        *side = NULL;
        tree_free(root);
        return trim_bst(kept, low, high);
    }
    root->left = trim_bst(root->left, low, high);
    root->right = trim_bst(root->right, low, high);
    return root;
}
