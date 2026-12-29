#include "subsets.h"

#include "vec.h"

static void backtrack(const int *nums, int n, int start, Vec *path, Vec2 *out) {
    vec2_push(out, vec_copy(path->data, path->len));
    for (int i = start; i < n; i++) {
        vec_push(path, nums[i]);
        backtrack(nums, n, i + 1, path, out);
        vec_pop(path);
    }
}

Vec2 subsets(const int *nums, int n) {
    Vec2 out = {0};
    Vec path = {0};
    backtrack(nums, n, 0, &path, &out);
    vec_free(&path);
    return out;
}
