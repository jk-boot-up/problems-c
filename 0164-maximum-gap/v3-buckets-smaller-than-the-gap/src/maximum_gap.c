#include "maximum_gap.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int maximum_gap(const int *nums, int n) {
    int min = INT_MAX, max = 0;
    for (int i = 0; i < n; i++) {
        min = imin(min, nums[i]);
        max = imax(max, nums[i]);
    }
    if (min == max) return 0;
    int width = imax(1, (max - min) / (n - 1)), buckets = (max - min) / width + 1;
    int *low = xmalloc((size_t)buckets * sizeof *low), *high = xcalloc((size_t)buckets, sizeof *high);
    for (int b = 0; b < buckets; b++) low[b] = -1; /* empty */
    for (int i = 0; i < n; i++) {
        int b = (nums[i] - min) / width;
        low[b] = low[b] < 0 ? nums[i] : imin(low[b], nums[i]);
        high[b] = imax(high[b], nums[i]);
    }
    int gap = 0, last = min;
    for (int b = 0; b < buckets; b++) {
        if (low[b] < 0) continue;
        gap = imax(gap, low[b] - last);
        last = high[b];
    }
    free(low);
    free(high);
    return gap;
}
