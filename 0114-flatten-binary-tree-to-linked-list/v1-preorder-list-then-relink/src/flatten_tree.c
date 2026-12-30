#include "flatten_tree.h"

#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"

static int preorder(TreeNode *n, TreeNode **out, int k) {
    if (!n) return k;
    out[k++] = n;
    k = preorder(n->left, out, k);
    return preorder(n->right, out, k);
}

void flatten(TreeNode *root) {
    if (!root) return;
    TreeNode **order = xmalloc((size_t)tree_size(root) * sizeof *order);
    int n = preorder(root, order, 0);
    for (int i = 0; i < n; i++) {
        order[i]->left = NULL;
        order[i]->right = i + 1 < n ? order[i + 1] : NULL;
    }
    free(order);
}
