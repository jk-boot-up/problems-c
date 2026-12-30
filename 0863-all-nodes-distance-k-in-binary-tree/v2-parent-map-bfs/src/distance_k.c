#include "distance_k.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "tree_node.h"
#include "vec.h"

static void store_parents(const TreeNode *node, const TreeNode *above, HashMap *parent) {
    if (!node) return;
    map_put(parent, (intptr_t)node, (intptr_t)above);
    store_parents(node->left, node, parent);
    store_parents(node->right, node, parent);
}

Vec distance_k(const TreeNode *root, const TreeNode *target, int k) {
    HashMap parent = {0}, seen = {0};
    store_parents(root, NULL, &parent);
    const TreeNode **queue = xmalloc((size_t)tree_size(root) * sizeof *queue);
    int head = 0, tail = 0;
    queue[tail++] = target;
    map_add(&seen, (intptr_t)target);
    for (int d = 0; d < k && head < tail; d++) {
        for (int level_end = tail; head < level_end; head++) {
            const TreeNode *n = queue[head], *above = (const TreeNode *)(intptr_t)map_get(&parent, (intptr_t)n, 0);
            const TreeNode *next[] = {n->left, n->right, above};
            for (int i = 0; i < 3; i++) {
                if (next[i] && map_add(&seen, (intptr_t)next[i])) queue[tail++] = next[i];
            }
        }
    }
    Vec out = {0};
    for (; head < tail; head++) vec_push(&out, queue[head]->val);
    free(queue);
    map_free(&parent);
    map_free(&seen);
    return out;
}
