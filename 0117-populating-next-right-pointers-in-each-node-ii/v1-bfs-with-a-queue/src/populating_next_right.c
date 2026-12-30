#include "populating_next_right.h"

#include <stdlib.h>

#include "alloc.h"

static int count(const Node *n) { return n ? 1 + count(n->left) + count(n->right) : 0; }

Node *connect(Node *root) {
    if (!root) return NULL;
    Node **queue = xmalloc((size_t)count(root) * sizeof *queue);
    int head = 0, tail = 0;
    queue[tail++] = root;
    while (head < tail) {
        Node *prev = NULL;
        for (int level_end = tail; head < level_end; head++) {
            Node *n = queue[head];
            if (prev) prev->next = n;
            prev = n;
            if (n->left) queue[tail++] = n->left;
            if (n->right) queue[tail++] = n->right;
        }
    }
    free(queue);
    return root;
}
