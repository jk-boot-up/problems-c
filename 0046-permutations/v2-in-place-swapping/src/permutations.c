#include "permutations.h"

#include <stdlib.h>

#include "util.h"
#include "vec.h"

static void permute_from(int *a, int n, int i, Vec2 *out) {
    if (i == n) {
        vec2_push(out, vec_copy(a, n));
        return;
    }
    for (int j = i; j < n; j++) {
        swap_int(&a[i], &a[j]);
        permute_from(a, n, i + 1, out);
        swap_int(&a[i], &a[j]);
    }
}

Vec2 permute(const int *nums, int n) {
    Vec2 out = {0};
    int *a = copy_ints(nums, n);
    permute_from(a, n, 0, &out);
    free(a);
    return out;
}
