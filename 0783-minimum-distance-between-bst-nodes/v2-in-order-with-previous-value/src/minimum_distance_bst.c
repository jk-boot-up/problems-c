#include "minimum_distance_bst.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"
#include "util.h"

int min_diff_in_bst(const TreeNode *root) {
    const TreeNode **stack = xmalloc((size_t)tree_size(root) * sizeof *stack), *cur = root, *prev = NULL;
    int size = 0, best = INT_MAX;
    while (cur || size > 0) {
        for (; cur; cur = cur->left) stack[size++] = cur;
        cur = stack[--size];
        if (prev) best = imin(best, cur->val - prev->val);
        prev = cur;
        cur = cur->right;
    }
    free(stack);
    return best;
}
