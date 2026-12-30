#include "kth_largest_in_stream.h"

#include <stdlib.h>

#include "alloc.h"
#include "heap.h"

struct KthLargest {
    int k;
    Heap heap; /* the k largest numbers, the smallest of them on top */
};

KthLargest *kth_largest_create(int k, const int *nums, int n) {
    KthLargest *s = xcalloc(1, sizeof *s);
    s->k = k;
    for (int i = 0; i < n; i++) kth_largest_add(s, nums[i]);
    return s;
}

int kth_largest_add(KthLargest *s, int val) {
    heap_push(&s->heap, val, 0, 0);
    if (s->heap.len > s->k) heap_pop(&s->heap);
    return (int)heap_top(&s->heap).key;
}

void kth_largest_free(KthLargest *s) {
    heap_free(&s->heap);
    free(s);
}
