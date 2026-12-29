#include "longest_zig_zag.h"

#include <stdbool.h>

#include "tree_node.h"
#include "util.h"

static int walk(const TreeNode *node, bool left) {
    int steps = -1;
    for (; node; left = !left, steps++) node = left ? node->left : node->right;
    return steps;
}

int longest_zigzag(const TreeNode *root) {
    if (!root) return 0;
    int here = imax(walk(root, true), walk(root, false));
    return imax(here, imax(longest_zigzag(root->left), longest_zigzag(root->right)));
}
