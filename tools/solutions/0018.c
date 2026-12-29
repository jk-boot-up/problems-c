//// h
/* Returns every different group of four values whose sum is target. The caller frees them. */
Vec2 four_sum(const int *nums, int n, int target);
//// v1
Vec2 four_sum(const int *nums, int n, int target) {
    int *a = copy_ints(nums, n);
    sort_ints(a, n);
    StrMap seen = {0}; /* the groups found, as text */
    Vec2 out = {0};
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            for (int k = j + 1; k < n; k++) {
                for (int l = k + 1; l < n; l++) {
                    if ((long long)a[i] + a[j] + a[k] + a[l] != target) continue;
                    char key[50];
                    snprintf(key, sizeof key, "%d,%d,%d,%d", a[i], a[j], a[k], a[l]);
                    if (smap_add(&seen, key)) vec2_push(&out, vec_copy((int[]){a[i], a[j], a[k], a[l]}, 4));
                }
            }
        }
    }
    smap_free(&seen);
    free(a);
    return out;
}
//// v2
Vec2 four_sum(const int *nums, int n, int target) {
    int *a = copy_ints(nums, n);
    sort_ints(a, n);
    Vec2 out = {0};
    for (int i = 0; i < n - 3; i++) {
        if (i > 0 && a[i] == a[i - 1]) continue;
        for (int j = i + 1; j < n - 2; j++) {
            if (j > i + 1 && a[j] == a[j - 1]) continue;
            int l = j + 1, r = n - 1;
            while (l < r) {
                long long sum = (long long)a[i] + a[j] + a[l] + a[r];
                if (sum < target) {
                    l++;
                } else if (sum > target) {
                    r--;
                } else {
                    vec2_push(&out, vec_copy((int[]){a[i], a[j], a[l], a[r]}, 4));
                    while (l < r && a[l] == a[l + 1]) l++;
                    while (l < r && a[r] == a[r - 1]) r--;
                    l++;
                    r--;
                }
            }
        }
    }
    free(a);
    return out;
}
//// test
TEST(examples) {
    CHECK_VEC2("[[-2,-1,1,2],[-2,0,0,2],[-1,0,0,1]]", four_sum(INTS(1, 0, -1, 0, -2, 2), 0));
    CHECK_VEC2("[[2,2,2,2]]", four_sum(INTS(2, 2, 2, 2, 2), 8));
}

TEST(overflow) {
    CHECK_VEC2("[]", four_sum(INTS(1000000000, 1000000000, 1000000000, 1000000000), -294967296));
}
