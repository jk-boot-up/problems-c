#include "minimum_depth.h"

#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"

int min_depth(const TreeNode *root) {
    if (!root) return 0;
    const TreeNode **queue = xmalloc((size_t)tree_size(root) * sizeof *queue);
    int head = 0, tail = 0, depth = 1, result = 0;
    queue[tail++] = root;
    while (!result) {
        for (int level_end = tail; head < level_end && !result; head++) {
            const TreeNode *n = queue[head];
            if (!n->left && !n->right) result = depth;
            if (n->left) queue[tail++] = n->left;
            if (n->right) queue[tail++] = n->right;
        }
        depth++;
    }
    free(queue);
    return result;
}
