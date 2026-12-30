#include "complete_tree.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"

bool is_complete_tree(const TreeNode *root) {
    const TreeNode **queue = xmalloc((2 * (size_t)tree_size(root) + 1) * sizeof *queue); /* also holds missing children */
    int head = 0, tail = 0;
    queue[tail++] = root;
    for (; queue[head]; head++) {
        queue[tail++] = queue[head]->left;
        queue[tail++] = queue[head]->right;
    }
    while (head < tail && !queue[head]) head++;
    free(queue);
    return head == tail;
}
