#include "sliding_window_maximum.h"

#include "heap.h"
#include "vec.h"

Vec max_sliding_window(const int *nums, int n, int k) {
    Vec out = {0};
    Heap heap = {0}; /* negated value -> its index, so the largest value is on top */
    for (int i = 0; i < n; i++) {
        heap_push(&heap, -(long long)nums[i], 0, i);
        while (heap_top(&heap).value <= i - k) heap_pop(&heap); /* it has left the window */
        if (i >= k - 1) vec_push(&out, nums[heap_top(&heap).value]);
    }
    heap_free(&heap);
    return out;
}
