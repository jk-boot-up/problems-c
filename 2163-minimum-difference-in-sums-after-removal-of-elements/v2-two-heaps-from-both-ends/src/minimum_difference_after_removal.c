#include "minimum_difference_after_removal.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "heap.h"
#include "util.h"

long long minimum_difference(const int *nums, int count) {
    int n = count / 3;
    long long *left = xmalloc(((size_t)n + 1) * sizeof *left); /* sum of the smallest n of the first n + i numbers */
    long long sum = 0, best = LLONG_MAX;
    Heap chosen = {0}; /* the largest on top */
    for (int i = 0; i < 2 * n; i++) {
        heap_push(&chosen, -nums[i], 0, 0);
        sum += nums[i];
        if (i >= n) sum += heap_pop(&chosen).key;
        if (i >= n - 1) left[i - n + 1] = sum;
    }
    chosen.len = 0; /* now the smallest on top */
    sum = 0;
    for (int i = 3 * n - 1; i >= n; i--) {
        heap_push(&chosen, nums[i], 0, 0);
        sum += nums[i];
        if (i < 2 * n) sum -= heap_pop(&chosen).key;
        if (i <= 2 * n) best = lmin(best, left[i - n] - sum);
    }
    free(left);
    heap_free(&chosen);
    return best;
}
