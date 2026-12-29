#include "kth_largest.h"

#include "heap.h"

int find_kth_largest(const int *nums, int n, int k) {
    Heap heap = {0}; /* the k largest values so far, the smallest of them on top */
    for (int i = 0; i < n; i++) {
        heap_push(&heap, nums[i], 0, 0);
        if (heap.len > k) heap_pop(&heap);
    }
    int kth = (int)heap_top(&heap).key;
    heap_free(&heap);
    return kth;
}
