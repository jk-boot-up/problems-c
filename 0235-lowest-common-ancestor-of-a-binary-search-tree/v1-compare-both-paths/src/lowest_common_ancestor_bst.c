#include "lowest_common_ancestor_bst.h"

#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"
#include "util.h"

/* Writes the nodes from the root to the target and returns their number. */
static int path_to(TreeNode *node, int target, TreeNode **path) {
    int len = 0;
    path[len++] = node;
    while (node->val != target) {
        node = target < node->val ? node->left : node->right;
        path[len++] = node;
    }
    return len;
}

TreeNode *lowest_common_ancestor(TreeNode *root, const TreeNode *p, const TreeNode *q) {
    size_t nodes = (size_t)tree_size(root);
    TreeNode **a = xmalloc(nodes * sizeof *a), **b = xmalloc(nodes * sizeof *b);
    int shared = imin(path_to(root, p->val, a), path_to(root, q->val, b)), i = 0;
    while (i + 1 < shared && a[i + 1] == b[i + 1]) i++;
    TreeNode *result = a[i];
    free(a);
    free(b);
    return result;
}
