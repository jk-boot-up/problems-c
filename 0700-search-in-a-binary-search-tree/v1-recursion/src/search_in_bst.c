#include "search_in_bst.h"

#include "tree_node.h"

TreeNode *search_bst(TreeNode *root, int val) {
    if (!root || root->val == val) return root;
    return search_bst(val < root->val ? root->left : root->right, val);
}
