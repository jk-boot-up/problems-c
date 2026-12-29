#include "combination_sum.h"

#include <stdlib.h>

#include "util.h"
#include "vec.h"

static void backtrack(const int *c, int n, int start, int remaining, Vec *path, Vec2 *out) {
    if (remaining == 0) {
        vec2_push(out, vec_copy(path->data, path->len));
        return;
    }
    for (int i = start; i < n && c[i] <= remaining; i++) {
        vec_push(path, c[i]);
        backtrack(c, n, i, remaining - c[i], path, out);
        vec_pop(path);
    }
}

Vec2 combination_sum(const int *candidates, int n, int target) {
    int *c = copy_ints(candidates, n);
    sort_ints(c, n);
    Vec2 out = {0};
    Vec path = {0};
    backtrack(c, n, 0, target, &path, &out);
    vec_free(&path);
    free(c);
    return out;
}
