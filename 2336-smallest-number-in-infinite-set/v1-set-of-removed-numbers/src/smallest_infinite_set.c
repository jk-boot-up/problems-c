#include "smallest_infinite_set.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"

struct SmallestInfiniteSet {
    HashMap removed;
};

SmallestInfiniteSet *smallest_infinite_set_create(void) { return xcalloc(1, sizeof(SmallestInfiniteSet)); }

int smallest_infinite_set_pop_smallest(SmallestInfiniteSet *s) {
    int x = 1;
    while (!map_add(&s->removed, x)) x++;
    return x;
}

void smallest_infinite_set_add_back(SmallestInfiniteSet *s, int num) { map_remove(&s->removed, num); }

void smallest_infinite_set_free(SmallestInfiniteSet *s) {
    map_free(&s->removed);
    free(s);
}
