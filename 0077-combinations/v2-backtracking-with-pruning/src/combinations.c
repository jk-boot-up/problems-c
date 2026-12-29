#include "combinations.h"

#include "vec.h"

static void backtrack(int n, int k, int start, Vec *path, Vec2 *out) {
    if (path->len == k) {
        vec2_push(out, vec_copy(path->data, k));
        return;
    }
    for (int i = start; i <= n - (k - path->len) + 1; i++) { /* leave enough numbers for the rest */
        vec_push(path, i);
        backtrack(n, k, i + 1, path, out);
        vec_pop(path);
    }
}

Vec2 combine(int n, int k) {
    Vec2 out = {0};
    Vec path = {0};
    backtrack(n, k, 1, &path, &out);
    vec_free(&path);
    return out;
}
