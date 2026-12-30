#include "count_intervals.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

struct CountIntervals {
    int (*intervals)[2]; /* {left, right}, without a common number */
    int size, capacity, count;
};

CountIntervals *count_intervals_create(void) { return xcalloc(1, sizeof(CountIntervals)); }

void count_intervals_add(CountIntervals *c, int left, int right) {
    int kept = 0, new_left = left, new_right = right;
    for (int i = 0; i < c->size; i++) {
        int l = c->intervals[i][0], r = c->intervals[i][1];
        if (r < left || l > right) {
            c->intervals[kept][0] = l;
            c->intervals[kept++][1] = r;
            continue;
        }
        new_left = imin(new_left, l);
        new_right = imax(new_right, r);
        c->count -= r - l + 1;
    }
    if (kept == c->capacity) {
        c->capacity = 2 * c->capacity + 8;
        c->intervals = xrealloc(c->intervals, (size_t)c->capacity * sizeof *c->intervals);
    }
    c->intervals[kept][0] = new_left;
    c->intervals[kept][1] = new_right;
    c->size = kept + 1;
    c->count += new_right - new_left + 1;
}

int count_intervals_count(const CountIntervals *c) { return c->count; }

void count_intervals_free(CountIntervals *c) {
    free(c->intervals);
    free(c);
}
