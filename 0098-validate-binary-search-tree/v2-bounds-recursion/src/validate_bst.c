#include "validate_bst.h"

#include <limits.h>
#include <stdbool.h>

#include "tree_node.h"

static bool valid(const TreeNode *n, long long low, long long high) {
    if (!n) return true;
    if (n->val <= low || n->val >= high) return false;
    return valid(n->left, low, n->val) && valid(n->right, n->val, high);
}

bool is_valid_bst(const TreeNode *root) {
    return valid(root, LLONG_MIN, LLONG_MAX);
}
