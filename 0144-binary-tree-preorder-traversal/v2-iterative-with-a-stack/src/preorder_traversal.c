#include "preorder_traversal.h"

#include <stdlib.h>

#include "tree_node.h"
#include "vec.h"

Vec preorder_traversal(const TreeNode *root) {
    Vec out = {0};
    if (!root) return out;
    const TreeNode **stack = malloc((size_t)tree_size(root) * sizeof *stack);
    int size = 0;
    stack[size++] = root;
    while (size > 0) {
        const TreeNode *n = stack[--size];
        vec_push(&out, n->val);
        if (n->right) stack[size++] = n->right;
        if (n->left) stack[size++] = n->left;
    }
    free(stack);
    return out;
}
