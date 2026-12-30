//// h
/* Returns every order of the n distinct values. The caller frees them. */
Vec2 permute(const int *nums, int n);
//// v1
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
//// v2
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
//// test
TEST(three) {
    CHECK_VEC2_ANY("[[1,2,3],[1,3,2],[2,1,3],[2,3,1],[3,1,2],[3,2,1]]", permute(INTS(1, 2, 3)));
}

TEST(count) {
    Vec2 out = permute(INTS(1, 2, 3, 4, 5, 6));
    CHECK_INT(720, out.len);
    vec2_free(&out);
}

TEST(single) {
    CHECK_VEC2("[[1]]", permute(INTS(1)));
}
