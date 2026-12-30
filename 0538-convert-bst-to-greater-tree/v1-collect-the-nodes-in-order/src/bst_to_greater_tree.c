#include "bst_to_greater_tree.h"

#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"

static void collect(TreeNode *node, TreeNode **nodes, int *size) {
    if (!node) return;
    collect(node->left, nodes, size);
    nodes[(*size)++] = node;
    collect(node->right, nodes, size);
}

TreeNode *convert_bst(TreeNode *root) {
    if (!root) return NULL;
    TreeNode **nodes = xmalloc((size_t)tree_size(root) * sizeof *nodes);
    int size = 0;
    collect(root, nodes, &size);
    for (int i = size - 2; i >= 0; i--) nodes[i]->val += nodes[i + 1]->val;
    free(nodes);
    return root;
}
