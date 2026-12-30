#include "right_side_view.h"

#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"
#include "vec.h"

Vec right_side_view(const TreeNode *root) {
    Vec out = {0};
    if (!root) return out;
    const TreeNode **queue = xmalloc((size_t)tree_size(root) * sizeof *queue);
    int head = 0, tail = 0;
    queue[tail++] = root;
    while (head < tail) {
        vec_push(&out, queue[tail - 1]->val); /* the queue holds exactly one level here */
        for (int level_end = tail; head < level_end; head++) {
            const TreeNode *n = queue[head];
            if (n->left) queue[tail++] = n->left;
            if (n->right) queue[tail++] = n->right;
        }
    }
    free(queue);
    return out;
}
