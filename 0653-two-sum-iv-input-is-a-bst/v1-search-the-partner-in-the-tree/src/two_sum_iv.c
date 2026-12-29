#include "two_sum_iv.h"

#include <stdbool.h>

#include "tree_node.h"

static bool visit(const TreeNode *node, const TreeNode *root, int k) {
    if (!node) return false;
    int wanted = k - node->val;
    const TreeNode *partner = root;
    while (partner && partner->val != wanted) partner = wanted < partner->val ? partner->left : partner->right;
    return (partner && partner != node) || visit(node->left, root, k) || visit(node->right, root, k);
}

bool find_target(const TreeNode *root, int k) {
    return visit(root, root, k);
}
