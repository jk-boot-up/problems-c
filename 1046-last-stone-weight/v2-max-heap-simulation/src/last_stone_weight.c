#include "last_stone_weight.h"

#include "heap.h"

int last_stone_weight(const int *stones, int n) {
    Heap heap = {0}; /* negated weights, so the heaviest stone is on top */
    for (int i = 0; i < n; i++) heap_push(&heap, -stones[i], 0, 0);
    while (heap.len > 1) {
        long long y = heap_pop(&heap).key, x = heap_pop(&heap).key;
        if (y < x) heap_push(&heap, y - x, 0, 0);
    }
    int last = heap.len == 0 ? 0 : (int)-heap_top(&heap).key;
    heap_free(&heap);
    return last;
}
