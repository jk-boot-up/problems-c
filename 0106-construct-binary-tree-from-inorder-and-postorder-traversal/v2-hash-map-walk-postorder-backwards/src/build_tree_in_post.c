#include "build_tree_in_post.h"

#include <stdlib.h>

#include "hash_map.h"
#include "tree_node.h"

/* Builds the subtree of inorder positions lo..hi; *next is the position of its root in postorder. */
static TreeNode *build(const int *postorder, const HashMap *inorder_index, int *next, int lo, int hi) {
    if (lo > hi) return NULL;
    TreeNode *root = tree_node(postorder[(*next)--], NULL, NULL);
    int m = (int)map_get(inorder_index, root->val, -1);
    root->right = build(postorder, inorder_index, next, m + 1, hi);
    root->left = build(postorder, inorder_index, next, lo, m - 1);
    return root;
}

TreeNode *build_tree(const int *inorder, const int *postorder, int n) {
    HashMap inorder_index = {0};
    for (int i = 0; i < n; i++) map_put(&inorder_index, inorder[i], i);
    int next = n - 1;
    TreeNode *root = build(postorder, &inorder_index, &next, 0, n - 1);
    map_free(&inorder_index);
    return root;
}
