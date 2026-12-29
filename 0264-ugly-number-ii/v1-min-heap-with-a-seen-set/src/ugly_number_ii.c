#include "ugly_number_ii.h"

#include "hash_map.h"
#include "heap.h"

int nth_ugly_number(int n) {
    Heap heap = {0};
    HashMap queued = {0};
    heap_push(&heap, 1, 0, 0);
    map_add(&queued, 1);
    long long x = 1;
    for (int k = 0; k < n; k++) {
        x = heap_pop(&heap).key;
        for (int f = 2; f <= 5; f += f == 2 ? 1 : 2) { /* 2, 3, 5 */
            if (map_add(&queued, x * f)) heap_push(&heap, x * f, 0, 0);
        }
    }
    heap_free(&heap);
    map_free(&queued);
    return (int)x;
}
