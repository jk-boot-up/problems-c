#include "design_hash_set.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

typedef struct Node {
    int key;
    struct Node *next;
} Node;

struct MyHashSet {
    Node **buckets;
    unsigned capacity; /* always a power of two */
    unsigned size;
};

static unsigned index_of(int key, unsigned capacity) {
    unsigned h = (unsigned)key;
    return (h ^ (h >> 16)) & (capacity - 1);
}

static void resize(MyHashSet *s) {
    unsigned capacity = 2 * s->capacity;
    Node **buckets = xcalloc(capacity, sizeof *buckets);
    for (unsigned b = 0; b < s->capacity; b++) {
        for (Node *n = s->buckets[b], *next; n; n = next) {
            next = n->next;
            unsigned i = index_of(n->key, capacity);
            n->next = buckets[i];
            buckets[i] = n;
        }
    }
    free(s->buckets);
    s->buckets = buckets;
    s->capacity = capacity;
}

MyHashSet *my_hash_set_create(void) {
    MyHashSet *s = xmalloc(sizeof *s);
    *s = (MyHashSet){xcalloc(16, sizeof(Node *)), 16, 0};
    return s;
}

void my_hash_set_add(MyHashSet *s, int key) {
    if (my_hash_set_contains(s, key)) return;
    Node *n = xmalloc(sizeof *n), **bucket = &s->buckets[index_of(key, s->capacity)];
    *n = (Node){key, *bucket};
    *bucket = n;
    if (++s->size > s->capacity * 3 / 4) resize(s);
}

bool my_hash_set_contains(const MyHashSet *s, int key) {
    for (const Node *n = s->buckets[index_of(key, s->capacity)]; n; n = n->next) {
        if (n->key == key) return true;
    }
    return false;
}

void my_hash_set_remove(MyHashSet *s, int key) {
    for (Node **link = &s->buckets[index_of(key, s->capacity)]; *link; link = &(*link)->next) {
        if ((*link)->key != key) continue;
        Node *gone = *link;
        *link = gone->next;
        free(gone);
        s->size--;
        return;
    }
}

void my_hash_set_free(MyHashSet *s) {
    for (unsigned b = 0; b < s->capacity; b++) {
        for (Node *n = s->buckets[b], *next; n; n = next) {
            next = n->next;
            free(n);
        }
    }
    free(s->buckets);
    free(s);
}
