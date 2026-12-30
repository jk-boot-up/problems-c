#include "clone_graph.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"

static long long address(const Node *n) { return (long long)(intptr_t)n; }

static Node *clone(const Node *node, HashMap *copy_of) {
    long long *existing = map_find(copy_of, address(node));
    if (existing) return (Node *)(intptr_t)*existing;
    Node *copy = xmalloc(sizeof *copy);
    *copy = (Node){node->val, node->count, xmalloc((size_t)(node->count + 1) * sizeof(Node *))};
    map_put(copy_of, address(node), address(copy)); /* before the recursion, so that cycles end */
    for (int i = 0; i < node->count; i++) copy->neighbors[i] = clone(node->neighbors[i], copy_of);
    return copy;
}

Node *clone_graph(const Node *node) {
    if (!node) return NULL;
    HashMap copy_of = {0};
    Node *copy = clone(node, &copy_of);
    map_free(&copy_of);
    return copy;
}
