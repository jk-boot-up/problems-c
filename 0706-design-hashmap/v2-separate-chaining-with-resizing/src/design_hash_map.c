#include "design_hash_map.h"

#include <stdlib.h>

#include "alloc.h"

typedef struct Node {
    int key, value;
    struct Node *next;
} Node;

struct DesignHashMap {
    Node **buckets;
    int capacity; /* always a power of two */
    int size;
};

DesignHashMap *design_hash_map_create(void) {
    DesignHashMap *m = xmalloc(sizeof *m);
    *m = (DesignHashMap){xcalloc(16, sizeof(Node *)), 16, 0};
    return m;
}

/* Returns the link that points to the node with this key, or the NULL link at the end of its chain. */
static Node **link_to(const DesignHashMap *m, int key) {
    Node **link = &m->buckets[(key ^ key >> 16) & (m->capacity - 1)];
    while (*link && (*link)->key != key) link = &(*link)->next;
    return link;
}

static void resize(DesignHashMap *m) {
    DesignHashMap larger = {xcalloc((size_t)m->capacity * 2, sizeof(Node *)), m->capacity * 2, m->size};
    for (int i = 0; i < m->capacity; i++) {
        for (Node *n = m->buckets[i], *next; n; n = next) {
            next = n->next;
            n->next = NULL;
            *link_to(&larger, n->key) = n;
        }
    }
    free(m->buckets);
    *m = larger;
}

void design_hash_map_put(DesignHashMap *m, int key, int value) {
    Node **link = link_to(m, key);
    if (*link) {
        (*link)->value = value;
        return;
    }
    *link = xmalloc(sizeof **link);
    **link = (Node){key, value, NULL};
    if (++m->size > m->capacity * 3 / 4) resize(m);
}

int design_hash_map_get(const DesignHashMap *m, int key) {
    const Node *n = *link_to(m, key);
    return n ? n->value : -1;
}

void design_hash_map_remove(DesignHashMap *m, int key) {
    Node **link = link_to(m, key), *n = *link;
    if (!n) return;
    *link = n->next;
    free(n);
    m->size--;
}

void design_hash_map_free(DesignHashMap *m) {
    for (int i = 0; i < m->capacity; i++) {
        for (Node *n = m->buckets[i], *next; n; n = next) {
            next = n->next;
            free(n);
        }
    }
    free(m->buckets);
    free(m);
}
