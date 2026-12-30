#include "kth_smallest_bst.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"
#include "util.h"

static int height(const TreeNode *n) { return n ? 1 + imax(height(n->left), height(n->right)) : 0; }

int kth_smallest(const TreeNode *root, int k) {
    const TreeNode **stack = xmalloc((size_t)height(root) * sizeof *stack), *n = root;
    int top = 0;
    while (true) {
        for (; n; n = n->left) stack[top++] = n;
        n = stack[--top];
        if (--k == 0) break;
        n = n->right;
    }
    free(stack);
    return n->val;
}
