#include "design_hash_set.h"

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#include "alloc.h"

struct MyHashSet {
    uint64_t bits[1000001 / 64 + 1];
};

MyHashSet *my_hash_set_create(void) { return xcalloc(1, sizeof(MyHashSet)); }

void my_hash_set_add(MyHashSet *s, int key) { s->bits[key / 64] |= UINT64_C(1) << key % 64; }

void my_hash_set_remove(MyHashSet *s, int key) { s->bits[key / 64] &= ~(UINT64_C(1) << key % 64); }

bool my_hash_set_contains(const MyHashSet *s, int key) { return s->bits[key / 64] >> key % 64 & 1; }

void my_hash_set_free(MyHashSet *s) { free(s); }
