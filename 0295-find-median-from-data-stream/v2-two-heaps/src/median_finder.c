#include "median_finder.h"

#include <stdlib.h>

#include "alloc.h"
#include "heap.h"

struct MedianFinder {
    Heap low;  /* the smaller half, with negated keys so that its largest value is on top */
    Heap high; /* the larger half, its smallest value on top */
};

MedianFinder *median_finder_create(void) { return xcalloc(1, sizeof(MedianFinder)); }

void median_finder_add_num(MedianFinder *m, int num) {
    heap_push(&m->low, -(long long)num, 0, 0);
    heap_push(&m->high, -heap_pop(&m->low).key, 0, 0);
    if (m->high.len > m->low.len) heap_push(&m->low, -heap_pop(&m->high).key, 0, 0);
}

double median_finder_find_median(const MedianFinder *m) {
    double low = (double)-heap_top(&m->low).key;
    return m->low.len > m->high.len ? low : (low + (double)heap_top(&m->high).key) / 2;
}

void median_finder_free(MedianFinder *m) {
    heap_free(&m->low);
    heap_free(&m->high);
    free(m);
}
