#include "permutations_ii.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

static void backtrack(const int *a, int n, bool *used, Vec *path, Vec2 *out) {
    if (path->len == n) {
        vec2_push(out, vec_copy(path->data, n));
        return;
    }
    for (int i = 0; i < n; i++) {
        /* Equal values are only used from left to right. */
        if (used[i] || (i > 0 && a[i] == a[i - 1] && !used[i - 1])) continue;
        used[i] = true;
        vec_push(path, a[i]);
        backtrack(a, n, used, path, out);
        vec_pop(path);
        used[i] = false;
    }
}

Vec2 permute_unique(const int *nums, int n) {
    int *a = copy_ints(nums, n);
    sort_ints(a, n);
    bool *used = xcalloc((size_t)n, sizeof *used);
    Vec2 out = {0};
    Vec path = {0};
    backtrack(a, n, used, &path, &out);
    vec_free(&path);
    free(used);
    free(a);
    return out;
}
