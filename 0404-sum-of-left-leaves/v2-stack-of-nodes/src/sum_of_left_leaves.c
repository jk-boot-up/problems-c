#include "sum_of_left_leaves.h"

#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"

int sum_of_left_leaves(const TreeNode *root) {
    const TreeNode **stack = xmalloc((size_t)tree_size(root) * sizeof *stack);
    int size = 0, sum = 0;
    stack[size++] = root;
    while (size > 0) {
        const TreeNode *node = stack[--size], *left = node->left;
        if (left && !left->left && !left->right) sum += left->val;
        if (node->right) stack[size++] = node->right;
        if (left) stack[size++] = left;
    }
    free(stack);
    return sum;
}
