#include "populating_next_right_perfect.h"

#include <stdlib.h>

#include "alloc.h"

void connect(Node *root) {
    if (!root) return;
    int width = 1, head = 0, tail = 0; /* width of the lowest level */
    for (const Node *n = root; n->left; n = n->left) width *= 2;
    Node **queue = xmalloc((size_t)(2 * width) * sizeof *queue);
    queue[tail++] = root;
    while (head < tail) {
        for (int level_end = tail; head < level_end; head++) {
            Node *node = queue[head];
            if (head + 1 < level_end) node->next = queue[head + 1];
            if (node->left) queue[tail++] = node->left;
            if (node->right) queue[tail++] = node->right;
        }
    }
    free(queue);
}
