//// h
/* Returns the numbers that occur in both arrays, each as often as in both of them, in any order. */
Vec intersect(const int *nums1, int n1, const int *nums2, int n2);
//// v1
Vec intersect(const int *nums1, int n1, const int *nums2, int n2) {
    bool *used = xcalloc((size_t)n2, sizeof *used);
    Vec out = {0};
    for (int i = 0; i < n1; i++) {
        for (int j = 0; j < n2; j++) {
            if (used[j] || nums2[j] != nums1[i]) continue;
            used[j] = true;
            vec_push(&out, nums1[i]);
            break;
        }
    }
    free(used);
    return out;
}
//// v2
Vec intersect(const int *nums1, int n1, const int *nums2, int n2) {
    int *a = copy_ints(nums1, n1), *b = copy_ints(nums2, n2);
    sort_ints(a, n1);
    sort_ints(b, n2);
    Vec out = {0};
    for (int i = 0, j = 0; i < n1 && j < n2;) {
        int x = a[i], y = b[j];
        if (x == y) vec_push(&out, x);
        if (x <= y) i++;
        if (x >= y) j++;
    }
    free(a);
    free(b);
    return out;
}
//// v3
Vec intersect(const int *nums1, int n1, const int *nums2, int n2) {
    HashMap count = {0};
    for (int i = 0; i < n1; i++) ++*map_at(&count, nums1[i]);
    Vec out = {0};
    for (int i = 0; i < n2; i++) {
        long long *left = map_find(&count, nums2[i]);
        if (!left || *left == 0) continue;
        vec_push(&out, nums2[i]);
        --*left;
    }
    map_free(&count);
    return out;
}
//// test
static Vec sorted(Vec v) {
    sort_ints(v.data, v.len);
    return v;
}

TEST(examples) {
    CHECK_VEC("[2,2]", intersect(INTS(1, 2, 2, 1), INTS(2, 2)));
    CHECK_VEC("[4,9]", sorted(intersect(INTS(4, 9, 5), INTS(9, 4, 9, 8, 4))));
}
