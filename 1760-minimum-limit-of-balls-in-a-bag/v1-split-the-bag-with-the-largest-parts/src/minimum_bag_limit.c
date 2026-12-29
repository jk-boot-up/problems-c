#include "minimum_bag_limit.h"

#include "heap.h"

/* Adds a bag that is divided into the given number of parts. */
static void add_bag(Heap *bags, long long size, long long parts) {
    long long largest = (size - 1) / parts + 1; /* rounded up */
    heap_push(bags, -largest, size, parts);
}

int minimum_size(const int *nums, int n, int max_operations) {
    Heap bags = {0}; /* the one with the largest part on top */
    for (int i = 0; i < n; i++) add_bag(&bags, nums[i], 1);
    for (int k = 0; k < max_operations; k++) {
        HeapItem bag = heap_pop(&bags);
        add_bag(&bags, bag.key2, bag.value + 1);
    }
    int result = (int)-heap_top(&bags).key;
    heap_free(&bags);
    return result;
}
