#include "clone_graph.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"

static long long address(const Node *n) { return (long long)(intptr_t)n; }

static Node *find(const HashMap *copy_of, const Node *n) { return (Node *)(intptr_t)map_get(copy_of, address(n), 0); }

static Node *new_copy(HashMap *copy_of, const Node *n) {
    Node *copy = xmalloc(sizeof *copy);
    *copy = (Node){n->val, n->count, xmalloc((size_t)(n->count + 1) * sizeof(Node *))};
    map_put(copy_of, address(n), address(copy));
    return copy;
}

Node *clone_graph(const Node *node) {
    if (!node) return NULL;
    HashMap copy_of = {0};
    const Node *queue[100]; /* values are distinct and at most 100, so there are at most 100 nodes */
    int head = 0, tail = 0;
    new_copy(&copy_of, node);
    queue[tail++] = node;
    while (head < tail) {
        const Node *cur = queue[head++];
        Node *copy = find(&copy_of, cur);
        for (int i = 0; i < cur->count; i++) {
            const Node *nb = cur->neighbors[i];
            Node *nb_copy = find(&copy_of, nb);
            if (!nb_copy) {
                nb_copy = new_copy(&copy_of, nb);
                queue[tail++] = nb;
            }
            copy->neighbors[i] = nb_copy;
        }
    }
    Node *result = find(&copy_of, node);
    map_free(&copy_of);
    return result;
}
