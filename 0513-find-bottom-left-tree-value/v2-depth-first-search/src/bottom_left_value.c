#include "bottom_left_value.h"

#include "tree_node.h"

static void visit(const TreeNode *node, int depth, int *deepest, int *value) {
    if (!node) return;
    if (depth > *deepest) { /* the first node on a new level */
        *deepest = depth;
        *value = node->val;
    }
    visit(node->left, depth + 1, deepest, value);
    visit(node->right, depth + 1, deepest, value);
}

int find_bottom_left_value(const TreeNode *root) {
    int deepest = 0, value = 0;
    visit(root, 1, &deepest, &value);
    return value;
}
