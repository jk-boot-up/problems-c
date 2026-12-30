#include "inorder_traversal.h"

#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"
#include "vec.h"

Vec inorder_traversal(const TreeNode *root) {
    Vec out = {0};
    const TreeNode **stack = xmalloc((size_t)tree_size(root) * sizeof *stack), *cur = root;
    int size = 0;
    while (cur || size > 0) {
        while (cur) {
            stack[size++] = cur;
            cur = cur->left;
        }
        cur = stack[--size];
        vec_push(&out, cur->val);
        cur = cur->right;
    }
    free(stack);
    return out;
}
