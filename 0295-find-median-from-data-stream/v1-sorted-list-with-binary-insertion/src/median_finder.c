#include "median_finder.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "vec.h"

struct MedianFinder {
    Vec sorted;
};

MedianFinder *median_finder_create(void) { return xcalloc(1, sizeof(MedianFinder)); }

void median_finder_add_num(MedianFinder *m, int num) {
    int lo = 0, hi = m->sorted.len;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (m->sorted.data[mid] < num) lo = mid + 1; else hi = mid;
    }
    vec_push(&m->sorted, num); /* makes room; now shift the larger values */
    int *data = m->sorted.data;
    memmove(data + lo + 1, data + lo, (size_t)(m->sorted.len - 1 - lo) * sizeof *data);
    data[lo] = num;
}

double median_finder_find_median(const MedianFinder *m) {
    int n = m->sorted.len;
    const int *data = m->sorted.data;
    return n % 2 == 1 ? data[n / 2] : (data[n / 2 - 1] + (double)data[n / 2]) / 2;
}

void median_finder_free(MedianFinder *m) {
    vec_free(&m->sorted);
    free(m);
}
