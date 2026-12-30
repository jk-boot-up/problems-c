//// h
/* Returns how many pairs with the sum k can be taken out of nums. */
int max_operations(const int *nums, int n, int k);
//// v1
int max_operations(const int *nums, int n, int k) {
    bool *used = xcalloc((size_t)n, sizeof *used);
    int pairs = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n && !used[i]; j++) {
            if (used[j] || nums[i] + nums[j] != k) continue;
            used[i] = used[j] = true;
            pairs++;
        }
    }
    free(used);
    return pairs;
}
//// v2
int max_operations(const int *nums, int n, int k) {
    int *a = copy_ints(nums, n);
    sort_ints(a, n);
    int left = 0, right = n - 1, pairs = 0;
    while (left < right) {
        int sum = a[left] + a[right];
        if (sum == k) pairs++;
        if (sum <= k) left++;
        if (sum >= k) right--;
    }
    free(a);
    return pairs;
}
//// v3
int max_operations(const int *nums, int n, int k) {
    HashMap waiting = {0}; /* number -> how many of it have no partner yet */
    int ops = 0;
    for (int i = 0; i < n; i++) {
        long long *partner = map_find(&waiting, k - nums[i]);
        if (partner && *partner > 0) {
            --*partner;
            ops++;
        } else {
            ++*map_at(&waiting, nums[i]);
        }
    }
    map_free(&waiting);
    return ops;
}
//// test
TEST(examples) {
    CHECK_INT(2, max_operations(INTS(1, 2, 3, 4), 5));
    CHECK_INT(1, max_operations(INTS(3, 1, 3, 4, 3), 6));
}
