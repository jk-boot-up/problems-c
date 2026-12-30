//// h
/* Returns every different order of nums, which may hold equal values. The caller frees them. */
Vec2 permute_unique(const int *nums, int n);
//// v1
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
//// v2
/* Changes a to the next larger order; returns false if there is none. */
static bool next(int *a, int n) {
    int i = n - 2;
    while (i >= 0 && a[i] >= a[i + 1]) i--;
    if (i < 0) return false;
    int j = n - 1;
    while (a[j] <= a[i]) j--;
    swap_int(&a[i], &a[j]);
    for (int l = i + 1, r = n - 1; l < r; l++, r--) swap_int(&a[l], &a[r]);
    return true;
}

Vec2 permute_unique(const int *nums, int n) {
    int *a = copy_ints(nums, n);
    sort_ints(a, n);
    Vec2 out = {0};
    do vec2_push(&out, vec_copy(a, n)); while (next(a, n));
    free(a);
    return out;
}
//// test
TEST(duplicates) {
    CHECK_VEC2("[[1,1,2],[1,2,1],[2,1,1]]", permute_unique(INTS(1, 1, 2)));
}

TEST(distinct) {
    Vec2 out = permute_unique(INTS(1, 2, 3));
    CHECK_INT(6, out.len);
    vec2_free(&out);
}
