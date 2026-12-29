#include "minimum_abs_difference.h"

#include <limits.h>
#include <stdlib.h>

#include "util.h"
#include "vec.h"

static int by_first(const void *a, const void *b) {
    return cmp_int(((const Vec *)a)->data, ((const Vec *)b)->data);
}

Vec2 minimum_abs_difference(const int *arr, int n) {
    Vec2 pairs = {0};
    int best = INT_MAX;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            int pair[] = {imin(arr[i], arr[j]), imax(arr[i], arr[j])}, gap = pair[1] - pair[0];
            if (gap < best) {
                best = gap;
                vec2_free(&pairs);
                pairs = (Vec2){0};
            }
            if (gap == best) vec2_push(&pairs, vec_copy(pair, 2));
        }
    }
    if (pairs.len > 0) qsort(pairs.data, (size_t)pairs.len, sizeof *pairs.data, by_first);
    return pairs;
}
