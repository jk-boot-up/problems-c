#include "pair_removal.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "heap.h"

typedef struct {
    long long value;
    int before, after; /* indices of the neighbours */
    bool gone;
} Item;

int minimum_pair_removal(const int *nums, int n) {
    Item *items = xmalloc((size_t)n * sizeof *items);
    Heap pairs = {0}; /* sum and left index */
    int falls = 0, operations = 0;
    for (int i = 0; i < n; i++) {
        items[i] = (Item){nums[i], i - 1, i + 1, false};
        if (i + 1 == n) break;
        heap_push(&pairs, (long long)nums[i] + nums[i + 1], i, 0);
        falls += nums[i] > nums[i + 1];
    }
    while (falls > 0) {
        HeapItem pair = heap_pop(&pairs);
        Item *a = &items[pair.key2];
        if (a->gone || a->after == n || a->value + items[a->after].value != pair.key) continue; /* outdated */
        Item *b = &items[a->after];
        Item *left = a->before >= 0 ? &items[a->before] : NULL, *right = b->after < n ? &items[b->after] : NULL;
        falls -= (left && left->value > a->value) + (a->value > b->value) + (right && b->value > right->value);
        a->value = pair.key;
        b->gone = true;
        a->after = b->after;
        operations++;
        if (left) {
            falls += left->value > a->value;
            heap_push(&pairs, left->value + a->value, a->before, 0);
        }
        if (right) {
            right->before = (int)pair.key2;
            falls += a->value > right->value;
            heap_push(&pairs, a->value + right->value, pair.key2, 0);
        }
    }
    free(items);
    heap_free(&pairs);
    return operations;
}
