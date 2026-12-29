//// h
/* Returns every subset of the n distinct values. The caller frees them. */
Vec2 subsets(const int *nums, int n);
//// v1
Vec2 subsets(const int *nums, int n) {
    Vec2 out = {0};
    for (int mask = 0; mask < (1 << n); mask++) {
        Vec s = {0};
        for (int i = 0; i < n; i++) {
            if (mask >> i & 1) vec_push(&s, nums[i]);
        }
        vec2_push(&out, s);
    }
    return out;
}
//// v2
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
//// test
TEST(three) {
    CHECK_VEC2_ANY("[[],[1],[1,2],[1,2,3],[1,3],[2],[2,3],[3]]", subsets(INTS(1, 2, 3)));
}

TEST(single) {
    CHECK_VEC2("[[],[0]]", subsets(INTS(0)));
}
