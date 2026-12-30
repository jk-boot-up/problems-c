#include "nary_max_depth.h"

#include <stdlib.h>

#include "alloc.h"

int max_depth(const Node *root) {
    if (!root) return 0;
    const Node **queue = xmalloc(sizeof *queue);
    int head = 0, tail = 0, capacity = 1, depth = 0;
    queue[tail++] = root;
    while (head < tail) {
        depth++;
        for (int level_end = tail; head < level_end; head++) {
            const Node *n = queue[head];
            if (tail + n->count > capacity) {
                capacity = 2 * (tail + n->count);
                queue = xrealloc(queue, (size_t)capacity * sizeof *queue);
            }
            for (int i = 0; i < n->count; i++) queue[tail++] = &n->children[i];
        }
    }
    free(queue);
    return depth;
}
