#include "postorder_traversal.h"

#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"
#include "util.h"
#include "vec.h"

Vec postorder_traversal(const TreeNode *root) {
    Vec out = {0};
    if (!root) return out;
    const TreeNode **stack = xmalloc((size_t)tree_size(root) * sizeof *stack);
    int size = 0;
    stack[size++] = root;
    while (size > 0) { /* visits node, right, left */
        const TreeNode *n = stack[--size];
        vec_push(&out, n->val);
        if (n->left) stack[size++] = n->left;
        if (n->right) stack[size++] = n->right;
    }
    free(stack);
    for (int l = 0, r = out.len - 1; l < r; l++, r--) swap_int(&out.data[l], &out.data[r]);
    return out;
}
