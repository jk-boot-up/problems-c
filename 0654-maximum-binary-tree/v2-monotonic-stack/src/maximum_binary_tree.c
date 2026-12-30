#include "maximum_binary_tree.h"

#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"

TreeNode *construct_maximum_binary_tree(const int *nums, int n) {
    if (n == 0) return NULL;
    TreeNode **stack = xmalloc((size_t)n * sizeof *stack); /* values fall from bottom to top */
    int size = 0;
    for (int i = 0; i < n; i++) {
        TreeNode *node = tree_node(nums[i], NULL, NULL);
        while (size > 0 && stack[size - 1]->val < nums[i]) node->left = stack[--size];
        if (size > 0) stack[size - 1]->right = node;
        stack[size++] = node;
    }
    TreeNode *root = stack[0];
    free(stack);
    return root;
}
