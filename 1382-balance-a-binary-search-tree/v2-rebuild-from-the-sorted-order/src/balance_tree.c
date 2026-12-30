#include "balance_tree.h"

#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"

/* Writes the nodes in sorted order to out and returns the end. */
static TreeNode **collect(TreeNode *node, TreeNode **out) {
    if (!node) return out;
    out = collect(node->left, out);
    *out++ = node;
    return collect(node->right, out);
}

static TreeNode *build(TreeNode **sorted, int from, int to) {
    if (from > to) return NULL;
    int mid = from + (to - from) / 2;
    TreeNode *root = sorted[mid];
    root->left = build(sorted, from, mid - 1);
    root->right = build(sorted, mid + 1, to);
    return root;
}

TreeNode *balance_bst(TreeNode *root) {
    int n = tree_size(root);
    TreeNode **sorted = xmalloc((size_t)n * sizeof *sorted);
    collect(root, sorted);
    root = build(sorted, 0, n - 1);
    free(sorted);
    return root;
}
