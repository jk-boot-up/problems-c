#include "average_of_subtree.h"

#include "tree_node.h"

static int sum(const TreeNode *t) { return t ? t->val + sum(t->left) + sum(t->right) : 0; }

static int size(const TreeNode *t) { return t ? 1 + size(t->left) + size(t->right) : 0; }

int average_of_subtree(const TreeNode *root) {
    if (!root) return 0;
    int own = root->val == sum(root) / size(root);
    return own + average_of_subtree(root->left) + average_of_subtree(root->right);
}
