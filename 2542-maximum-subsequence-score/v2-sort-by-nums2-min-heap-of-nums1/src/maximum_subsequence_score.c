#include "maximum_subsequence_score.h"

#include <stdlib.h>

#include "alloc.h"
#include "heap.h"
#include "util.h"

typedef struct {
    int factor; /* from nums2 */
    int value;  /* from nums1 */
} Item;

long long max_score(const int *nums1, const int *nums2, int n, int k) {
    Item *items = xmalloc((size_t)n * sizeof *items);
    for (int i = 0; i < n; i++) items[i] = (Item){nums2[i], nums1[i]};
    qsort(items, (size_t)n, sizeof *items, cmp_first);
    Heap heap = {0}; /* the k largest values so far, the smallest of them on top */
    long long sum = 0, best = 0;
    for (int i = n - 1; i >= 0; i--) { /* from the largest factor to the smallest */
        heap_push(&heap, items[i].value, 0, 0);
        sum += items[i].value;
        if (heap.len > k) sum -= heap_pop(&heap).key;
        if (heap.len == k) best = lmax(best, sum * items[i].factor);
    }
    heap_free(&heap);
    free(items);
    return best;
}
