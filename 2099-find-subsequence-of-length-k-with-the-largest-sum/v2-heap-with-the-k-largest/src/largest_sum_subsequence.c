#include "largest_sum_subsequence.h"

#include "heap.h"
#include "util.h"

void max_subsequence(const int *nums, int n, int k, int *out) {
    Heap heap = {0}; /* numbers with their index, the smallest number on top */
    for (int i = 0; i < n; i++) {
        heap_push(&heap, nums[i], 0, i);
        if (heap.len > k) heap_pop(&heap);
    }
    for (int i = 0; i < k; i++) out[i] = (int)heap_pop(&heap).value;
    sort_ints(out, k);
    for (int i = 0; i < k; i++) out[i] = nums[out[i]];
    heap_free(&heap);
}
