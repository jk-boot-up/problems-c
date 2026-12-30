#include "two_sum_iv.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "tree_node.h"

bool find_target(const TreeNode *root, int k) {
    HashMap seen = {0};
    const TreeNode **stack = xmalloc((size_t)tree_size(root) * sizeof *stack);
    int size = 0;
    bool found = false;
    stack[size++] = root;
    while (size > 0 && !found) {
        const TreeNode *n = stack[--size];
        found = map_has(&seen, k - n->val);
        map_add(&seen, n->val);
        if (n->left) stack[size++] = n->left;
        if (n->right) stack[size++] = n->right;
    }
    map_free(&seen);
    free(stack);
    return found;
}
