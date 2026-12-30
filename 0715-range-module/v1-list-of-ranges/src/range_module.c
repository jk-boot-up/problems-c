#include "range_module.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

typedef struct {
    int left, right;
} Range;

struct RangeModule {
    Range *ranges;
    int size;
};

RangeModule *range_module_create(void) { return xcalloc(1, sizeof(RangeModule)); }

/* Takes over the new array of ranges. */
static void set_ranges(RangeModule *m, Range *ranges, int size) {
    free(m->ranges);
    m->ranges = ranges;
    m->size = size;
}

void range_module_add(RangeModule *m, int left, int right) {
    Range *next = xmalloc(((size_t)m->size + 1) * sizeof *next);
    int size = 0;
    for (int i = 0; i < m->size; i++) {
        Range r = m->ranges[i];
        if (r.right < left || r.left > right) {
            next[size++] = r;
        } else {
            left = imin(left, r.left);
            right = imax(right, r.right);
        }
    }
    next[size++] = (Range){left, right};
    set_ranges(m, next, size);
}

bool range_module_query(const RangeModule *m, int left, int right) {
    for (int i = 0; i < m->size; i++) {
        if (m->ranges[i].left <= left && right <= m->ranges[i].right) return true;
    }
    return false;
}

void range_module_remove(RangeModule *m, int left, int right) {
    Range *next = xmalloc((2 * (size_t)m->size + 1) * sizeof *next);
    int size = 0;
    for (int i = 0; i < m->size; i++) {
        Range r = m->ranges[i];
        if (r.left < imin(r.right, left)) next[size++] = (Range){r.left, imin(r.right, left)};
        if (imax(r.left, right) < r.right) next[size++] = (Range){imax(r.left, right), r.right};
    }
    set_ranges(m, next, size);
}

void range_module_free(RangeModule *m) {
    free(m->ranges);
    free(m);
}
