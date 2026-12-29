#include "prune_tree.h"

#include <stdbool.h>
#include <stdlib.h>

#include "tree_node.h"

static bool contains_one(const TreeNode *t) {
    return t && (t->val == 1 || contains_one(t->left) || contains_one(t->right));
}

TreeNode *prune_tree(TreeNode *root) {
    if (!contains_one(root)) {
        tree_free(root);
        return NULL;
    }
    root->left = prune_tree(root->left);
    root->right = prune_tree(root->right);
    return root;
}
