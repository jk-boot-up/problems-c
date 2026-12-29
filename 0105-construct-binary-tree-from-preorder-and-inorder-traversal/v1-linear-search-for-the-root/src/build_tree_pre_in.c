#include "build_tree_pre_in.h"

#include <stdlib.h>

#include "tree_node.h"

/* Builds the subtree of inorder[lo..hi]; *next is the position of its root in preorder. */
static TreeNode *build(const int *preorder, const int *inorder, int *next, int lo, int hi) {
    if (lo > hi) return NULL;
    TreeNode *root = tree_node(preorder[(*next)++], NULL, NULL);
    int m = lo;
    while (inorder[m] != root->val) m++;
    root->left = build(preorder, inorder, next, lo, m - 1);
    root->right = build(preorder, inorder, next, m + 1, hi);
    return root;
}

TreeNode *build_tree(const int *preorder, const int *inorder, int n) {
    int next = 0;
    return build(preorder, inorder, &next, 0, n - 1);
}
