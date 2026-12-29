#include "permutations_ii.h"

#include <stdbool.h>
#include <stdlib.h>

#include "util.h"
#include "vec.h"

/* Changes a to the next larger order; returns false if there is none. */
static bool next(int *a, int n) {
    int i = n - 2;
    while (i >= 0 && a[i] >= a[i + 1]) i--;
    if (i < 0) return false;
    int j = n - 1;
    while (a[j] <= a[i]) j--;
    swap_int(&a[i], &a[j]);
    for (int l = i + 1, r = n - 1; l < r; l++, r--) swap_int(&a[l], &a[r]);
    return true;
}

Vec2 permute_unique(const int *nums, int n) {
    int *a = copy_ints(nums, n);
    sort_ints(a, n);
    Vec2 out = {0};
    do vec2_push(&out, vec_copy(a, n)); while (next(a, n));
    free(a);
    return out;
}
