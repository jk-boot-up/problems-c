#include "tree_directions.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "tree_node.h"

/* Stores the parent of each node and returns the node with this value. */
static const TreeNode *link_parents(const TreeNode *node, const TreeNode *up, HashMap *parent, int value) {
    if (!node) return NULL;
    map_put(parent, (intptr_t)node, (intptr_t)up);
    const TreeNode *l = link_parents(node->left, node, parent, value), *r = link_parents(node->right, node, parent, value);
    return node->val == value ? node : l ? l : r;
}

char *get_directions(const TreeNode *root, int start_value, int dest_value) {
    HashMap parent = {0}, from = {0}; /* from: reached node -> the node before it */
    const TreeNode *start = link_parents(root, NULL, &parent, start_value);
    const TreeNode **queue = xmalloc((size_t)parent.size * sizeof *queue), *node;
    int head = 0, tail = 0;
    queue[tail++] = start;
    map_put(&from, (intptr_t)start, 0);
    while ((node = queue[head++])->val != dest_value) {
        const TreeNode *next[] = {node->left, node->right, (const TreeNode *)(intptr_t)map_get(&parent, (intptr_t)node, 0)};
        for (int i = 0; i < 3; i++) {
            if (!next[i] || map_has(&from, (intptr_t)next[i])) continue;
            map_put(&from, (intptr_t)next[i], (intptr_t)node);
            queue[tail++] = next[i];
        }
    }
    int length = 0;
    for (const TreeNode *n = node; n != start; n = (const TreeNode *)(intptr_t)map_get(&from, (intptr_t)n, 0)) length++;
    char *way = xmalloc((size_t)length + 1);
    way[length] = '\0';
    while (node != start) { /* backwards */
        const TreeNode *before = (const TreeNode *)(intptr_t)map_get(&from, (intptr_t)node, 0);
        way[--length] = before->left == node ? 'L' : before->right == node ? 'R' : 'U';
        node = before;
    }
    map_free(&parent);
    map_free(&from);
    free(queue);
    return way;
}
