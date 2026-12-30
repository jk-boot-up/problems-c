#include "average_of_levels.h"

#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"

double *average_of_levels(const TreeNode *root, int *out_n) {
    int size = tree_size(root), head = 0, tail = 0, levels = 0;
    const TreeNode **queue = xmalloc((size_t)size * sizeof *queue);
    double *out = xmalloc((size_t)size * sizeof *out);
    queue[tail++] = root;
    while (head < tail) {
        int width = tail - head;
        long long sum = 0;
        for (int level_end = tail; head < level_end; head++) {
            const TreeNode *n = queue[head];
            sum += n->val;
            if (n->left) queue[tail++] = n->left;
            if (n->right) queue[tail++] = n->right;
        }
        out[levels++] = (double)sum / width;
    }
    free(queue);
    *out_n = levels;
    return out;
}
