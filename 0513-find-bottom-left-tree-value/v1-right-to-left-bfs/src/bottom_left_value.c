#include "bottom_left_value.h"

#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"

int find_bottom_left_value(const TreeNode *root) {
    const TreeNode **queue = xmalloc((size_t)tree_size(root) * sizeof *queue), *node = root;
    int head = 0, tail = 0;
    queue[tail++] = root;
    while (head < tail) {
        node = queue[head++];
        if (node->right) queue[tail++] = node->right;
        if (node->left) queue[tail++] = node->left;
    }
    free(queue);
    return node->val;
}
