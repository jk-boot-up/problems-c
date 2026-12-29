#include "maximum_path_sum.h"

#include "tree_node.h"
#include "util.h"

/* Best sum of a path that starts at the node and only goes down. */
static int down(const TreeNode *node) {
    if (!node) return 0;
    return node->val + imax(0, imax(down(node->left), down(node->right)));
}

int max_path_sum(const TreeNode *root) {
    int best = root->val + imax(0, down(root->left)) + imax(0, down(root->right));
    if (root->left) best = imax(best, max_path_sum(root->left));
    if (root->right) best = imax(best, max_path_sum(root->right));
    return best;
}
