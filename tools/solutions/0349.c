//// h
/* Returns the numbers that occur in both arrays, each of them once, in any order. */
Vec intersection(const int *nums1, int n1, const int *nums2, int n2);
//// v1
static bool contains(const int *a, int n, int x) {
    for (int i = 0; i < n; i++) {
        if (a[i] == x) return true;
    }
    return false;
}

Vec intersection(const int *nums1, int n1, const int *nums2, int n2) {
    Vec out = {0};
    for (int i = 0; i < n1; i++) {
        if (!contains(out.data, out.len, nums1[i]) && contains(nums2, n2, nums1[i])) vec_push(&out, nums1[i]);
    }
    return out;
}
//// v2
Vec intersection(const int *nums1, int n1, const int *nums2, int n2) {
    int *a = copy_ints(nums1, n1), *b = copy_ints(nums2, n2);
    sort_ints(a, n1);
    sort_ints(b, n2);
    Vec out = {0};
    for (int i = 0, j = 0; i < n1 && j < n2;) {
        if (a[i] < b[j]) {
            i++;
        } else if (a[i] > b[j]) {
            j++;
        } else {
            if (out.len == 0 || vec_top(&out) != a[i]) vec_push(&out, a[i]);
            i++;
            j++;
        }
    }
    free(a);
    free(b);
    return out;
}
//// v3
Vec intersection(const int *nums1, int n1, const int *nums2, int n2) {
    HashMap set = {0};
    for (int i = 0; i < n1; i++) map_add(&set, nums1[i]);
    Vec out = {0};
    for (int i = 0; i < n2; i++) {
        if (map_remove(&set, nums2[i])) vec_push(&out, nums2[i]); /* removed, so it cannot be found twice */
    }
    map_free(&set);
    return out;
}
//// test
static Vec sorted(Vec v) {
    sort_ints(v.data, v.len);
    return v;
}

TEST(examples) {
    CHECK_VEC("[2]", intersection(INTS(1, 2, 2, 1), INTS(2, 2)));
    CHECK_VEC("[4,9]", sorted(intersection(INTS(4, 9, 5), INTS(9, 4, 9, 8, 4))));
}
