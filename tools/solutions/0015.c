//// h
/* Returns every distinct triplet of values that adds up to 0. The caller frees it. */
Vec2 three_sum(const int *nums, int n);
//// v1
Vec2 three_sum(const int *nums, int n) {
    int *a = copy_ints(nums, n);
    sort_ints(a, n);
    Vec2 out = {0};
    StrMap found = {0};
    for (int i = 0; i < n - 2; i++) {
        HashMap seen = {0};
        for (int j = i + 1; j < n; j++) {
            int need = -a[i] - a[j];
            if (map_has(&seen, need)) {
                char key[40];
                snprintf(key, sizeof key, "%d,%d,%d", a[i], need, a[j]);
                if (smap_add(&found, key)) vec2_push(&out, vec_copy((int[]){a[i], need, a[j]}, 3));
            }
            map_add(&seen, a[j]);
        }
        map_free(&seen);
    }
    smap_free(&found);
    free(a);
    return out;
}
//// v2
Vec2 three_sum(const int *nums, int n) {
    int *a = copy_ints(nums, n);
    sort_ints(a, n);
    Vec2 out = {0};
    for (int i = 0; i < n - 2 && a[i] <= 0; i++) {
        if (i > 0 && a[i] == a[i - 1]) {
            continue;
        }
        int l = i + 1, r = n - 1;
        while (l < r) {
            int sum = a[i] + a[l] + a[r];
            if (sum < 0) {
                l++;
            } else if (sum > 0) {
                r--;
            } else {
                vec2_push(&out, vec_copy((int[]){a[i], a[l], a[r]}, 3));
                while (l < r && a[l] == a[l + 1]) l++;
                while (l < r && a[r] == a[r - 1]) r--;
                l++;
                r--;
            }
        }
    }
    free(a);
    return out;
}
//// sub
A `Set<List<Integer>>` removes duplicates. => A hash set of the triplets, written as text, removes duplicates.
//// test
TEST(example1) {
    CHECK_VEC2_ANY("[[-1,-1,2],[-1,0,1]]", three_sum(INTS(-1, 0, 1, 2, -1, -4)));
}

TEST(none) {
    CHECK_VEC2("[]", three_sum(INTS(0, 1, 1)));
}

TEST(zeros) {
    CHECK_VEC2("[[0,0,0]]", three_sum(INTS(0, 0, 0, 0)));
}
