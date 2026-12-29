#include "delete_leaves_with_value.h"

#include <stdbool.h>
#include <stdlib.h>

#include "tree_node.h"

static TreeNode *pass(TreeNode *node, int target, bool *changed) {
    if (!node) return NULL;
    if (!node->left && !node->right && node->val == target) {
        *changed = true;
        free(node);
        return NULL;
    }
    node->left = pass(node->left, target, changed);
    node->right = pass(node->right, target, changed);
    return node;
}

TreeNode *remove_leaf_nodes(TreeNode *root, int target) {
    bool changed;
    do {
        changed = false;
        root = pass(root, target, &changed);
    } while (changed);
    return root;
}
