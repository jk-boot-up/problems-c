#include "flowers_in_full_bloom.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

/* Returns how many of the sorted values are smaller than x. */
static int below(const int *sorted, int n, int x) {
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (sorted[mid] < x) lo = mid + 1; else hi = mid;
    }
    return lo;
}

void full_bloom_flowers(int (*flowers)[2], int n, const int *people, int count, int *answer) {
    int *starts = xmalloc((size_t)n * sizeof *starts), *ends = xmalloc((size_t)n * sizeof *ends);
    for (int i = 0; i < n; i++) {
        starts[i] = flowers[i][0];
        ends[i] = flowers[i][1];
    }
    sort_ints(starts, n);
    sort_ints(ends, n);
    for (int j = 0; j < count; j++) answer[j] = below(starts, n, people[j] + 1) - below(ends, n, people[j]);
    free(starts);
    free(ends);
}
