#include "symmetric_tree.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"

bool is_symmetric(const TreeNode *root) {
    if (!root) return true;
    /* every node adds at most two pointers to the queue */
    const TreeNode **queue = xmalloc((size_t)(2 * tree_size(root) + 2) * sizeof *queue);
    int head = 0, tail = 0;
    bool symmetric = true;
    queue[tail++] = root->left;
    queue[tail++] = root->right;
    while (head < tail && symmetric) {
        const TreeNode *a = queue[head++], *b = queue[head++];
        if (!a && !b) continue;
        if (!a || !b || a->val != b->val) {
            symmetric = false;
        } else {
            queue[tail++] = a->left;
            queue[tail++] = b->right;
            queue[tail++] = a->right;
            queue[tail++] = b->left;
        }
    }
    free(queue);
    return symmetric;
}
