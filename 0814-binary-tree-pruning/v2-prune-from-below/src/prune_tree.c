#include "prune_tree.h"

#include <stdlib.h>

#include "tree_node.h"

TreeNode *prune_tree(TreeNode *root) {
    if (!root) return NULL;
    root->left = prune_tree(root->left);
    root->right = prune_tree(root->right);
    if (root->val == 1 || root->left || root->right) return root;
    free(root);
    return NULL;
}
