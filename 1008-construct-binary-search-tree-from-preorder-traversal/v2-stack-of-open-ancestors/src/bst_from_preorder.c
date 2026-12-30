#include "bst_from_preorder.h"

#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"

TreeNode *bst_from_preorder(const int *preorder, int n) {
    TreeNode **stack = xmalloc((size_t)n * sizeof *stack), *root = tree_node(preorder[0], NULL, NULL);
    int size = 0;
    stack[size++] = root;
    for (int i = 1; i < n; i++) {
        TreeNode *node = tree_node(preorder[i], NULL, NULL), *parent = NULL;
        while (size > 0 && stack[size - 1]->val < node->val) parent = stack[--size];
        if (parent) parent->right = node;
        else stack[size - 1]->left = node;
        stack[size++] = node;
    }
    free(stack);
    return root;
}
