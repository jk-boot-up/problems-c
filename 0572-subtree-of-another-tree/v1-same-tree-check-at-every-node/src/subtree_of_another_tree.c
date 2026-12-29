#include "subtree_of_another_tree.h"

#include <stdbool.h>

#include "tree_node.h"

static bool same(const TreeNode *a, const TreeNode *b) {
    if (!a || !b) return a == b;
    return a->val == b->val && same(a->left, b->left) && same(a->right, b->right);
}

bool is_subtree(const TreeNode *root, const TreeNode *sub_root) {
    if (!root) return false;
    return same(root, sub_root) || is_subtree(root->left, sub_root) || is_subtree(root->right, sub_root);
}
