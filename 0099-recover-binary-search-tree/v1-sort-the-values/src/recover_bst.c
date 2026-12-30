#include "recover_bst.h"

#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"
#include "util.h"

static void collect(TreeNode *node, TreeNode **nodes, int *values, int *size) {
    if (!node) return;
    collect(node->left, nodes, values, size);
    nodes[*size] = node;
    values[(*size)++] = node->val;
    collect(node->right, nodes, values, size);
}

void recover_tree(TreeNode *root) {
    size_t n = (size_t)tree_size(root);
    TreeNode **nodes = xmalloc(n * sizeof *nodes);
    int *values = xmalloc(n * sizeof *values), size = 0;
    collect(root, nodes, values, &size);
    sort_ints(values, size);
    for (int i = 0; i < size; i++) nodes[i]->val = values[i];
    free(nodes);
    free(values);
}
