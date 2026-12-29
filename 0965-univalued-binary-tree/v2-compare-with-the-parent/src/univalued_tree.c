#include "univalued_tree.h"

#include <stdbool.h>

#include "tree_node.h"

static bool all(const TreeNode *t, int value) {
    return !t || (t->val == value && all(t->left, value) && all(t->right, value));
}

bool is_unival_tree(const TreeNode *root) { return all(root, root->val); }
