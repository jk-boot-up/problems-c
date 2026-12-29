//// h
/* Returns two rows: the values found only in nums1 and those found only in nums2, each once. The caller frees them. */
Vec2 find_difference(const int *nums1, int n1, const int *nums2, int n2);
//// v1
static bool contains(const int *a, int n, int x) {
    for (int i = 0; i < n; i++) {
        if (a[i] == x) return true;
    }
    return false;
}

static Vec only_in(const int *a, int n, const int *b, int m) {
    Vec out = {0};
    for (int i = 0; i < n; i++) {
        if (!contains(out.data, out.len, a[i]) && !contains(b, m, a[i])) vec_push(&out, a[i]);
    }
    return out;
}

Vec2 find_difference(const int *nums1, int n1, const int *nums2, int n2) {
    Vec2 out = {0};
    vec2_push(&out, only_in(nums1, n1, nums2, n2));
    vec2_push(&out, only_in(nums2, n2, nums1, n1));
    return out;
}
//// v2
static HashMap set_of(const int *nums, int n) {
    HashMap set = {0};
    for (int i = 0; i < n; i++) map_add(&set, nums[i]);
    return set;
}

/* The values of a that are not in b. */
static Vec only_in(const HashMap *a, const HashMap *b) {
    Vec out = {0};
    for (MapEntry *e = map_next(a, NULL); e; e = map_next(a, e)) {
        if (!map_has(b, e->key)) vec_push(&out, (int)e->key);
    }
    return out;
}

Vec2 find_difference(const int *nums1, int n1, const int *nums2, int n2) {
    HashMap a = set_of(nums1, n1), b = set_of(nums2, n2);
    Vec2 out = {0};
    vec2_push(&out, only_in(&a, &b));
    vec2_push(&out, only_in(&b, &a));
    map_free(&a);
    map_free(&b);
    return out;
}
//// test
static Vec2 sorted_rows(Vec2 rows) {
    for (int i = 0; i < rows.len; i++) sort_ints(rows.data[i].data, rows.data[i].len);
    return rows;
}

TEST(examples) {
    CHECK_VEC2("[[1,3],[4,6]]", sorted_rows(find_difference(INTS(1, 2, 3), INTS(2, 4, 6))));
    CHECK_VEC2("[[3],[]]", sorted_rows(find_difference(INTS(1, 2, 3, 3), INTS(1, 1, 2, 2))));
}
