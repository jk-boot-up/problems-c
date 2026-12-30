#include "maximum_level_sum.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"

int max_level_sum(const TreeNode *root) {
    const TreeNode **queue = xmalloc((size_t)tree_size(root) * sizeof *queue);
    int head = 0, tail = 0, best = INT_MIN, best_level = 0;
    queue[tail++] = root;
    for (int level = 1; head < tail; level++) {
        int sum = 0;
        for (int level_end = tail; head < level_end; head++) {
            const TreeNode *n = queue[head];
            sum += n->val;
            if (n->left) queue[tail++] = n->left;
            if (n->right) queue[tail++] = n->right;
        }
        if (sum > best) {
            best = sum;
            best_level = level;
        }
    }
    free(queue);
    return best_level;
}
