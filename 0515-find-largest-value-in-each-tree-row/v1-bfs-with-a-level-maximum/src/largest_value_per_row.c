#include "largest_value_per_row.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"
#include "util.h"
#include "vec.h"

Vec largest_values(const TreeNode *root) {
    Vec out = {0};
    if (!root) return out;
    const TreeNode **queue = xmalloc((size_t)tree_size(root) * sizeof *queue);
    int head = 0, tail = 0;
    queue[tail++] = root;
    while (head < tail) {
        int best = INT_MIN;
        for (int level_end = tail; head < level_end; head++) {
            const TreeNode *n = queue[head];
            best = imax(best, n->val);
            if (n->left) queue[tail++] = n->left;
            if (n->right) queue[tail++] = n->right;
        }
        vec_push(&out, best);
    }
    free(queue);
    return out;
}
