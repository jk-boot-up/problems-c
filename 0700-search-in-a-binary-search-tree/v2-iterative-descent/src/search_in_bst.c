#include "search_in_bst.h"

#include "tree_node.h"

TreeNode *search_bst(TreeNode *root, int val) {
    TreeNode *n = root;
    while (n && n->val != val) n = val < n->val ? n->left : n->right;
    return n;
}
