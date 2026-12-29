#include "combination_sum_iii.h"

#include "vec.h"

static void extend(int start, int k, int left, Vec *path, Vec2 *out) {
    if (path->len == k) {
        if (left == 0) vec2_push(out, vec_copy(path->data, path->len));
        return;
    }
    for (int d = start; d <= 9 && d <= left; d++) {
        vec_push(path, d);
        extend(d + 1, k, left - d, path, out);
        vec_pop(path);
    }
}

Vec2 combination_sum3(int k, int n) {
    Vec path = {0};
    Vec2 out = {0};
    extend(1, k, n, &path, &out);
    vec_free(&path);
    return out;
}
