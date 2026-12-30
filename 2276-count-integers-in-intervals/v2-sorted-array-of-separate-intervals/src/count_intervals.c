#include "count_intervals.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

struct CountIntervals {
    int (*intervals)[2]; /* {left, right}, sorted, without a common number */
    int size, capacity, count;
};

CountIntervals *count_intervals_create(void) { return xcalloc(1, sizeof(CountIntervals)); }

void count_intervals_add(CountIntervals *c, int left, int right) {
    int lo = 0, hi = c->size; /* search the number of intervals that begin at right or before */
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (c->intervals[mid][0] <= right) lo = mid + 1; else hi = mid;
    }
    int from = lo; /* the intervals from here up to lo are swallowed */
    while (from > 0 && c->intervals[from - 1][1] >= left) {
        const int *other = c->intervals[--from];
        c->count -= other[1] - other[0] + 1;
        left = imin(left, other[0]);
        right = imax(right, other[1]);
    }
    int size = c->size - (lo - from) + 1;
    if (size > c->capacity) {
        c->capacity = 2 * size + 8;
        c->intervals = xrealloc(c->intervals, (size_t)c->capacity * sizeof *c->intervals);
    }
    memmove(c->intervals + from + 1, c->intervals + lo, (size_t)(c->size - lo) * sizeof *c->intervals);
    c->intervals[from][0] = left;
    c->intervals[from][1] = right;
    c->size = size;
    c->count += right - left + 1;
}

int count_intervals_count(const CountIntervals *c) { return c->count; }

void count_intervals_free(CountIntervals *c) {
    free(c->intervals);
    free(c);
}
