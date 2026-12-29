#include "bst_from_preorder.h"

#include <limits.h>
#include <stdlib.h>

#include "tree_node.h"

/* Builds the subtree of all next values up to bound; *values moves on to the first unused one. */
static TreeNode *build(const int **values, const int *end, int bound) {
    if (*values == end || **values > bound) return NULL;
    TreeNode *node = tree_node(*(*values)++, NULL, NULL);
    node->left = build(values, end, node->val);
    node->right = build(values, end, bound);
    return node;
}

TreeNode *bst_from_preorder(const int *preorder, int n) {
    return build(&preorder, preorder + n, INT_MAX);
}
