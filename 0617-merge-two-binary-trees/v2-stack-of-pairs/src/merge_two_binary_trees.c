#include "merge_two_binary_trees.h"

#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"

typedef struct {
    TreeNode *a, *b;
} Pair;

TreeNode *merge_trees(TreeNode *root1, TreeNode *root2) {
    if (!root1) return root2;
    if (!root2) return root1;
    Pair *stack = xmalloc((size_t)tree_size(root1) * sizeof *stack);
    int size = 0;
    stack[size++] = (Pair){root1, root2};
    while (size > 0) {
        TreeNode *a = stack[--size].a, *b = stack[size].b;
        a->val += b->val;
        if (!a->right) a->right = b->right;
        else if (b->right) stack[size++] = (Pair){a->right, b->right};
        if (!a->left) a->left = b->left;
        else if (b->left) stack[size++] = (Pair){a->left, b->left};
        free(b); /* its children have a new parent or wait on the stack */
    }
    free(stack);
    return root1;
}
