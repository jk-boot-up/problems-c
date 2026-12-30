//// h
/* Returns every combination of the distinct candidates, each usable many times, that adds up to target. The caller frees them. */
Vec2 combination_sum(const int *candidates, int n, int target);
//// v1
Vec2 combination_sum(const int *candidates, int n, int target) {
    int *sorted = copy_ints(candidates, n);
    sort_ints(sorted, n);
    Vec2 *ways = xcalloc((size_t)target + 1, sizeof *ways); /* ways[s] holds the combinations with sum s */
    vec2_push(&ways[0], (Vec){0});
    for (int i = 0; i < n; i++) {
        for (int s = sorted[i]; s <= target; s++) {
            const Vec2 *smaller = &ways[s - sorted[i]];
            for (int k = 0; k < smaller->len; k++) {
                Vec longer = vec_copy(smaller->data[k].data, smaller->data[k].len);
                vec_push(&longer, sorted[i]);
                vec2_push(&ways[s], longer);
            }
        }
    }
    Vec2 result = ways[target];
    for (int s = 0; s < target; s++) vec2_free(&ways[s]);
    free(ways);
    free(sorted);
    return result;
}
//// v2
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
//// test
TEST(example1) {
    CHECK_VEC2("[[2,2,3],[7]]", combination_sum(INTS(2, 3, 6, 7), 7));
}

TEST(example2) {
    CHECK_VEC2("[[2,2,2,2],[2,3,3],[3,5]]", combination_sum(INTS(2, 3, 5), 8));
}

TEST(none) {
    CHECK_VEC2("[]", combination_sum(INTS(2), 1));
}
