#include "path_sum.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"

typedef struct {
    const TreeNode *node;
    int sum; /* from the root to this node */
} Entry;

bool has_path_sum(const TreeNode *root, int target_sum) {
    if (!root) return false;
    Entry *stack = xmalloc((size_t)tree_size(root) * sizeof *stack);
    int size = 0;
    bool found = false;
    stack[size++] = (Entry){root, root->val};
    while (size > 0 && !found) {
        Entry e = stack[--size];
        const TreeNode *left = e.node->left, *right = e.node->right;
        found = !left && !right && e.sum == target_sum;
        if (right) stack[size++] = (Entry){right, e.sum + right->val};
        if (left) stack[size++] = (Entry){left, e.sum + left->val};
    }
    free(stack);
    return found;
}
