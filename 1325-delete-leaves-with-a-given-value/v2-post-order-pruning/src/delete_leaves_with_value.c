#include "delete_leaves_with_value.h"

#include <stdlib.h>

#include "tree_node.h"

TreeNode *remove_leaf_nodes(TreeNode *root, int target) {
    if (!root) return NULL;
    root->left = remove_leaf_nodes(root->left, target);
    root->right = remove_leaf_nodes(root->right, target);
    if (root->left || root->right || root->val != target) return root;
    free(root);
    return NULL;
}
