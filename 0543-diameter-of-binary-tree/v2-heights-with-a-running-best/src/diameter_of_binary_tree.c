#include "diameter_of_binary_tree.h"

#include "tree_node.h"
#include "util.h"

static int height(const TreeNode *n, int *best) {
    if (!n) return 0;
    int l = height(n->left, best), r = height(n->right, best);
    *best = imax(*best, l + r);
    return 1 + imax(l, r);
}

int diameter_of_binary_tree(const TreeNode *root) {
    int best = 0;
    height(root, &best);
    return best;
}
