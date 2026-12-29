#include "tree_from_pre_post.h"

#include <stdlib.h>

#include "tree_node.h"

TreeNode *construct_from_pre_post(const int *preorder, const int *postorder, int n) {
    if (n == 0) return NULL;
    TreeNode *root = tree_node(preorder[0], NULL, NULL);
    if (n == 1) return root;
    int left = 1; /* size of the left subtree */
    while (postorder[left - 1] != preorder[1]) left++;
    root->left = construct_from_pre_post(preorder + 1, postorder, left);
    root->right = construct_from_pre_post(preorder + 1 + left, postorder + left, n - 1 - left);
    return root;
}
