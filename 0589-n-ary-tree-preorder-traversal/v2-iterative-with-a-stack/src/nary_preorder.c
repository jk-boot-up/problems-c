#include "nary_preorder.h"

#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

Vec preorder(const Node *root) {
    Vec out = {0};
    if (!root) return out;
    const Node **stack = xmalloc(sizeof *stack);
    int size = 0, capacity = 1;
    stack[size++] = root;
    while (size > 0) {
        const Node *n = stack[--size];
        vec_push(&out, n->val);
        if (size + n->count > capacity) {
            capacity = 2 * (size + n->count);
            stack = xrealloc(stack, (size_t)capacity * sizeof *stack);
        }
        for (int i = n->count - 1; i >= 0; i--) stack[size++] = &n->children[i];
    }
    free(stack);
    return out;
}
