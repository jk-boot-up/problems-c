#include "longest_univalue_path.h"

#include "tree_node.h"
#include "util.h"

/* Returns the edges on the longest way down with the value of this node. */
static int arm(const TreeNode *node, int *best) {
    if (!node) return 0;
    int l = arm(node->left, best), r = arm(node->right, best);
    l = node->left && node->left->val == node->val ? l + 1 : 0;
    r = node->right && node->right->val == node->val ? r + 1 : 0;
    *best = imax(*best, l + r);
    return imax(l, r);
}

int longest_univalue_path(const TreeNode *root) {
    int best = 0;
    arm(root, &best);
    return best;
}
