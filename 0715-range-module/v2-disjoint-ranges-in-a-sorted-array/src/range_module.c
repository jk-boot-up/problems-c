#include "range_module.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

typedef struct {
    int left, right;
} Range;

struct RangeModule {
    Range *ranges; /* in ascending order; they do not even touch */
    int size, capacity;
};

RangeModule *range_module_create(void) { return xcalloc(1, sizeof(RangeModule)); }

/* Returns the index of the first range that ends at x or later. */
static int first_ending(const RangeModule *m, int x) {
    int lo = 0, hi = m->size;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (m->ranges[mid].right < x) lo = mid + 1; else hi = mid;
    }
    return lo;
}

/* Returns the index of the first range that starts behind x. */
static int first_starting_behind(const RangeModule *m, int x) {
    int lo = 0, hi = m->size;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (m->ranges[mid].left <= x) lo = mid + 1; else hi = mid;
    }
    return lo;
}

/* Puts count other ranges in the place of those with the indices from up to, but without, to. */
static void replace(RangeModule *m, int from, int to, const Range *others, int count) {
    int size = m->size - (to - from) + count;
    if (size > m->capacity) {
        m->capacity = 2 * size;
        m->ranges = xrealloc(m->ranges, (size_t)m->capacity * sizeof(Range));
    }
    if (size == 0) {
        m->size = 0;
        return;
    }
    memmove(m->ranges + from + count, m->ranges + to, (size_t)(m->size - to) * sizeof(Range));
    memcpy(m->ranges + from, others, (size_t)count * sizeof(Range));
    m->size = size;
}

void range_module_add(RangeModule *m, int left, int right) {
    int from = first_ending(m, left), to = first_starting_behind(m, right);
    if (from < to) { /* these overlap or touch */
        left = imin(left, m->ranges[from].left);
        right = imax(right, m->ranges[to - 1].right);
    }
    replace(m, from, to, &(Range){left, right}, 1);
}

bool range_module_query(const RangeModule *m, int left, int right) {
    int i = first_starting_behind(m, left) - 1;
    return i >= 0 && m->ranges[i].right >= right;
}

void range_module_remove(RangeModule *m, int left, int right) {
    int from = first_ending(m, left + 1), to = first_starting_behind(m, right - 1), count = 0;
    if (from >= to) return;
    Range first = m->ranges[from], last = m->ranges[to - 1], rest[2]; /* what sticks out on both sides */
    if (first.left < left) rest[count++] = (Range){first.left, left};
    if (last.right > right) rest[count++] = (Range){right, last.right};
    replace(m, from, to, rest, count);
}

void range_module_free(RangeModule *m) {
    free(m->ranges);
    free(m);
}
