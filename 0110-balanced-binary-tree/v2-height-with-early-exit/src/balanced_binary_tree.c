#include "balanced_binary_tree.h"

#include <stdbool.h>
#include <stdlib.h>

#include "tree_node.h"
#include "util.h"

/* Height of the tree, or -1 if it is not balanced. */
static int height(const TreeNode *n) {
    if (!n) return 0;
    int l = height(n->left);
    if (l < 0) return -1;
    int r = height(n->right);
    if (r < 0 || abs(l - r) > 1) return -1;
    return 1 + imax(l, r);
}

bool is_balanced(const TreeNode *root) {
    return height(root) >= 0;
}
