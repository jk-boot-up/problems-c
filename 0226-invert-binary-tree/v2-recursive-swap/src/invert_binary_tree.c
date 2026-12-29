#include "invert_binary_tree.h"

#include <stdlib.h>

#include "tree_node.h"

TreeNode *invert_tree(TreeNode *root) {
    if (!root) return NULL;
    TreeNode *left = invert_tree(root->left);
    root->left = invert_tree(root->right);
    root->right = left;
    return root;
}
