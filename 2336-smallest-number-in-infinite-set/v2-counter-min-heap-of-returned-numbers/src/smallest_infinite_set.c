#include "smallest_infinite_set.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "heap.h"

struct SmallestInfiniteSet {
    int next; /* this number and all larger ones were never removed */
    Heap returned;
    HashMap in_heap;
};

SmallestInfiniteSet *smallest_infinite_set_create(void) {
    SmallestInfiniteSet *s = xcalloc(1, sizeof *s);
    s->next = 1;
    return s;
}

int smallest_infinite_set_pop_smallest(SmallestInfiniteSet *s) {
    if (s->returned.len == 0) return s->next++;
    long long x = heap_pop(&s->returned).key;
    map_remove(&s->in_heap, x);
    return (int)x;
}

void smallest_infinite_set_add_back(SmallestInfiniteSet *s, int num) {
    if (num < s->next && map_add(&s->in_heap, num)) heap_push(&s->returned, num, 0, 0);
}

void smallest_infinite_set_free(SmallestInfiniteSet *s) {
    heap_free(&s->returned);
    map_free(&s->in_heap);
    free(s);
}
