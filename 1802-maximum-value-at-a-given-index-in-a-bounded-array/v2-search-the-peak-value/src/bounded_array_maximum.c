#include "bounded_array_maximum.h"

#include "util.h"

/* Returns the smallest sum of the cells on one side of the peak. */
static long long side(long long peak, long long length) {
    long long falling = lmin(peak - 1, length);
    return falling * (peak - 1 + peak - falling) / 2 + (length - falling);
}

int max_value(int n, int index, int max_sum) {
    int lo = 1, hi = max_sum;
    while (lo < hi) {
        int v = hi - (hi - lo) / 2;
        if (v + side(v, index) + side(v, n - 1 - index) <= max_sum) lo = v; else hi = v - 1;
    }
    return lo;
}
