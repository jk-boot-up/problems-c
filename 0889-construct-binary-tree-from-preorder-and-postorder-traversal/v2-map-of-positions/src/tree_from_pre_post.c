#include "tree_from_pre_post.h"

#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"

/* Builds the subtree of this size whose values begin at the indices pre and post; place: index in the postorder. */
static TreeNode *build(const int *preorder, const int *place, int pre, int post, int size) {
    if (size == 0) return NULL;
    TreeNode *root = tree_node(preorder[pre], NULL, NULL);
    if (size == 1) return root;
    int left = place[preorder[pre + 1]] - post + 1;
    root->left = build(preorder, place, pre + 1, post, left);
    root->right = build(preorder, place, pre + 1 + left, post + left, size - 1 - left);
    return root;
}

TreeNode *construct_from_pre_post(const int *preorder, const int *postorder, int n) {
    int *place = xmalloc(((size_t)n + 1) * sizeof *place);
    for (int i = 0; i < n; i++) place[postorder[i]] = i;
    TreeNode *root = build(preorder, place, 0, 0, n);
    free(place);
    return root;
}
