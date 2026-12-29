#include "minimum_abs_difference.h"

#include <limits.h>
#include <stdlib.h>

#include "util.h"
#include "vec.h"

Vec2 minimum_abs_difference(const int *arr, int n) {
    int *a = copy_ints(arr, n), best = INT_MAX;
    Vec2 pairs = {0};
    sort_ints(a, n);
    for (int i = 1; i < n; i++) best = imin(best, a[i] - a[i - 1]);
    for (int i = 1; i < n; i++) {
        if (a[i] - a[i - 1] == best) vec2_push(&pairs, vec_copy(a + i - 1, 2));
    }
    free(a);
    return pairs;
}
