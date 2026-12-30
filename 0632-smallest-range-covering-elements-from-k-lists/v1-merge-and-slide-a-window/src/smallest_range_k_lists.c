#include "smallest_range_k_lists.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

typedef struct {
    int value, list;
} Item;

static int by_value(const void *a, const void *b) {
    return cmp_int(&((const Item *)a)->value, &((const Item *)b)->value);
}

void smallest_range(const Vec *lists, int k, int range[2]) {
    int total = 0, size = 0, left = 0, missing = k;
    for (int i = 0; i < k; i++) total += lists[i].len;
    Item *all = xmalloc((size_t)total * sizeof *all);
    int *count = xcalloc((size_t)k, sizeof *count); /* numbers of each list in the window */
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < lists[i].len; j++) all[size++] = (Item){lists[i].data[j], i};
    }
    qsort(all, (size_t)total, sizeof *all, by_value);
    long long best = LLONG_MAX;
    for (int right = 0; right < total; right++) {
        if (count[all[right].list]++ == 0) missing--;
        for (; missing == 0; left++) {
            long long length = (long long)all[right].value - all[left].value;
            if (length < best) {
                best = length;
                range[0] = all[left].value;
                range[1] = all[right].value;
            }
            if (--count[all[left].list] == 0) missing++;
        }
    }
    free(all);
    free(count);
}
