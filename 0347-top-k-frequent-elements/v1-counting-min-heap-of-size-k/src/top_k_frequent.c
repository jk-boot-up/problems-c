#include "top_k_frequent.h"

#include <stdlib.h>

#include "hash_map.h"
#include "heap.h"
#include "vec.h"

Vec top_k_frequent(const int *nums, int n, int k) {
    HashMap count = {0};
    for (int i = 0; i < n; i++) ++*map_at(&count, nums[i]);
    Heap heap = {0}; /* the k most frequent values so far, the rarest of them on top */
    for (MapEntry *e = map_next(&count, NULL); e; e = map_next(&count, e)) {
        heap_push(&heap, e->value, 0, e->key);
        if (heap.len > k) heap_pop(&heap);
    }
    Vec out = {0};
    while (heap.len > 0) vec_push(&out, (int)heap_pop(&heap).value);
    heap_free(&heap);
    map_free(&count);
    return out;
}
