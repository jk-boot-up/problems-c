#include "score_after_operations.h"

#include "heap.h"

long long max_k_elements(int *nums, int n, int k) {
    Heap heap = {0}; /* negative numbers, so the largest one is on top */
    for (int i = 0; i < n; i++) heap_push(&heap, -nums[i], 0, 0);
    long long score = 0;
    while (k-- > 0) {
        long long x = -heap_pop(&heap).key;
        score += x;
        heap_push(&heap, -((x + 2) / 3), 0, 0);
    }
    heap_free(&heap);
    return score;
}
