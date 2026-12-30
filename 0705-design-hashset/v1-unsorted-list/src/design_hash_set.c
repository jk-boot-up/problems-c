#include "design_hash_set.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

struct MyHashSet {
    Vec keys;
};

/* Returns the index of the key, or -1. */
static int find(const MyHashSet *s, int key) {
    int i = s->keys.len - 1;
    while (i >= 0 && s->keys.data[i] != key) i--;
    return i;
}

MyHashSet *my_hash_set_create(void) { return xcalloc(1, sizeof(MyHashSet)); }

void my_hash_set_add(MyHashSet *s, int key) {
    if (find(s, key) < 0) vec_push(&s->keys, key);
}

void my_hash_set_remove(MyHashSet *s, int key) {
    int i = find(s, key);
    if (i < 0) return;
    int last = vec_pop(&s->keys);
    if (i < s->keys.len) s->keys.data[i] = last; /* the last key fills the gap */
}

bool my_hash_set_contains(const MyHashSet *s, int key) { return find(s, key) >= 0; }

void my_hash_set_free(MyHashSet *s) {
    vec_free(&s->keys);
    free(s);
}
