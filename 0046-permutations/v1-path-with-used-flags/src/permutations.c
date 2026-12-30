#include "permutations.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

static void backtrack(const int *nums, int n, bool *used, Vec *path, Vec2 *out) {
    if (path->len == n) {
        vec2_push(out, vec_copy(path->data, n));
        return;
    }
    for (int i = 0; i < n; i++) {
        if (used[i]) continue;
        used[i] = true;
        vec_push(path, nums[i]);
        backtrack(nums, n, used, path, out);
        vec_pop(path);
        used[i] = false;
    }
}

Vec2 permute(const int *nums, int n) {
    Vec2 out = {0};
    Vec path = {0};
    bool *used = xcalloc((size_t)n, sizeof *used);
    backtrack(nums, n, used, &path, &out);
    vec_free(&path);
    free(used);
    return out;
}
