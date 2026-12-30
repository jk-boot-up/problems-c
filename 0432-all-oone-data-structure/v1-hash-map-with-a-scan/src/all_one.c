#include "all_one.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"

struct AllOne {
    StrMap count;
};

AllOne *all_one_create(void) { return xcalloc(1, sizeof(AllOne)); }

void all_one_inc(AllOne *a, const char *key) { ++*smap_at(&a->count, key); }

void all_one_dec(AllOne *a, const char *key) {
    if (--*smap_at(&a->count, key) == 0) smap_remove(&a->count, key);
}

const char *all_one_get_max_key(const AllOne *a) {
    const MapEntry *best = NULL;
    for (MapEntry *e = NULL; (e = smap_next(&a->count, e));) {
        if (!best || e->value > best->value) best = e;
    }
    return best ? best->str : "";
}

const char *all_one_get_min_key(const AllOne *a) {
    const MapEntry *best = NULL;
    for (MapEntry *e = NULL; (e = smap_next(&a->count, e));) {
        if (!best || e->value < best->value) best = e;
    }
    return best ? best->str : "";
}

void all_one_free(AllOne *a) {
    smap_free(&a->count);
    free(a);
}
