#include "subsets_ii.h"

#include <stdlib.h>

#include "util.h"
#include "vec.h"

static void backtrack(const int *a, int n, int start, Vec *path, Vec2 *out) {
    vec2_push(out, vec_copy(path->data, path->len));
    for (int i = start; i < n; i++) {
        if (i > start && a[i] == a[i - 1]) continue; /* the same subsets again */
        vec_push(path, a[i]);
        backtrack(a, n, i + 1, path, out);
        vec_pop(path);
    }
}

Vec2 subsets_with_dup(const int *nums, int n) {
    int *a = copy_ints(nums, n);
    sort_ints(a, n);
    Vec2 out = {0};
    Vec path = {0};
    backtrack(a, n, 0, &path, &out);
    vec_free(&path);
    free(a);
    return out;
}
