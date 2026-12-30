#include "maximum_width.h"

#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"
#include "util.h"

typedef struct {
    const TreeNode *node;
    long long position;
} Item;

int width_of_binary_tree(const TreeNode *root) {
    Item *queue = xmalloc((size_t)tree_size(root) * sizeof *queue);
    int head = 0, tail = 0;
    long long best = 0;
    queue[tail++] = (Item){root, 0};
    while (head < tail) {
        long long first = queue[head].position;
        best = lmax(best, queue[tail - 1].position - first + 1);
        for (int level_end = tail; head < level_end; head++) {
            const TreeNode *n = queue[head].node;
            long long position = queue[head].position - first; /* begins at 0 again, so it stays small */
            if (n->left) queue[tail++] = (Item){n->left, 2 * position};
            if (n->right) queue[tail++] = (Item){n->right, 2 * position + 1};
        }
    }
    free(queue);
    return (int)best;
}
