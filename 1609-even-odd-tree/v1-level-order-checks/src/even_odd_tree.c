#include "even_odd_tree.h"

#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"

bool is_even_odd_tree(const TreeNode *root) {
    const TreeNode **queue = xmalloc((size_t)tree_size(root) * sizeof *queue);
    int head = 0, tail = 0;
    bool valid = true, even = true;
    queue[tail++] = root;
    for (; head < tail && valid; even = !even) {
        long long before = even ? LLONG_MIN : LLONG_MAX;
        for (int level_end = tail; head < level_end; head++) {
            const TreeNode *n = queue[head];
            if (even && (n->val % 2 == 0 || n->val <= before)) valid = false;
            if (!even && (n->val % 2 == 1 || n->val >= before)) valid = false;
            before = n->val;
            if (n->left) queue[tail++] = n->left;
            if (n->right) queue[tail++] = n->right;
        }
    }
    free(queue);
    return valid;
}
