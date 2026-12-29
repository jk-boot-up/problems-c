#include "insert_into_bst.h"

#include <stdlib.h>

#include "tree_node.h"

TreeNode *insert_into_bst(TreeNode *root, int val) {
    if (!root) return tree_node(val, NULL, NULL);
    if (val < root->val) root->left = insert_into_bst(root->left, val);
    else root->right = insert_into_bst(root->right, val);
    return root;
}
