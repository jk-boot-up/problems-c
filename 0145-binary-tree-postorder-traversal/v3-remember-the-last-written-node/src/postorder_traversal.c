#include "postorder_traversal.h"

#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"
#include "vec.h"

Vec postorder_traversal(const TreeNode *root) {
    Vec out = {0};
    const TreeNode **stack = xmalloc((size_t)(tree_size(root) + 1) * sizeof *stack), *node = root, *last = NULL;
    int size = 0;
    while (node || size > 0) {
        for (; node; node = node->left) stack[size++] = node;
        const TreeNode *top = stack[size - 1];
        if (top->right && top->right != last) { /* the right side comes first */
            node = top->right;
            continue;
        }
        last = stack[--size];
        vec_push(&out, last->val);
    }
    free(stack);
    return out;
}
