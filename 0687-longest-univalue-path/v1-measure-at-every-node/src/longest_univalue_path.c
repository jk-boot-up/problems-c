#include "longest_univalue_path.h"

#include "tree_node.h"
#include "util.h"

/* Nodes on the longest way down from here with only this value. */
static int arm(const TreeNode *node, int value) {
    if (!node || node->val != value) return 0;
    return 1 + imax(arm(node->left, value), arm(node->right, value));
}

int longest_univalue_path(const TreeNode *root) {
    if (!root) return 0;
    int here = arm(root->left, root->val) + arm(root->right, root->val);
    return imax(here, imax(longest_univalue_path(root->left), longest_univalue_path(root->right)));
}
