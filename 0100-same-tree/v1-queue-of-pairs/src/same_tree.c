#include "same_tree.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"

bool is_same_tree(const TreeNode *p, const TreeNode *q) {
    /* every node of p adds at most two pairs to the queue */
    const TreeNode *(*queue)[2] = xmalloc((size_t)(2 * tree_size(p) + 1) * sizeof *queue);
    int head = 0, tail = 0;
    bool same = true;
    queue[tail][0] = p;
    queue[tail++][1] = q;
    while (head < tail && same) {
        const TreeNode *a = queue[head][0], *b = queue[head++][1];
        if (!a && !b) continue;
        same = a && b && a->val == b->val;
        if (!same) break;
        queue[tail][0] = a->left;
        queue[tail++][1] = b->left;
        queue[tail][0] = a->right;
        queue[tail++][1] = b->right;
    }
    free(queue);
    return same;
}
