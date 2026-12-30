//// h
/* Returns the length of the shortest subarray whose sum is at least target, or 0. All values are positive. */
int min_sub_array_len(int target, const int *nums, int n);
//// v1
int min_sub_array_len(int target, const int *nums, int n) {
    int *pre = xcalloc((size_t)n + 1, sizeof *pre);
    for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + nums[i];
    int best = INT_MAX;
    for (int i = 0; i < n; i++) {
        int lo = i + 1, hi = n;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (pre[mid] - pre[i] >= target) hi = mid; else lo = mid + 1;
        }
        if (pre[lo] - pre[i] >= target) best = imin(best, lo - i);
    }
    free(pre);
    return best == INT_MAX ? 0 : best;
}
//// v2
int min_sub_array_len(int target, const int *nums, int n) {
    int left = 0, sum = 0, best = INT_MAX;
    for (int right = 0; right < n; right++) {
        sum += nums[right];
        while (sum >= target) {
            best = imin(best, right - left + 1);
            sum -= nums[left++];
        }
    }
    return best == INT_MAX ? 0 : best;
}
//// test
TEST(example1) {
    CHECK_INT(2, min_sub_array_len(7, INTS(2, 3, 1, 2, 4, 3)));
}

TEST(single_element_suffices) {
    CHECK_INT(1, min_sub_array_len(4, INTS(1, 4, 4)));
}

TEST(impossible) {
    CHECK_INT(0, min_sub_array_len(11, INTS(1, 1, 1, 1, 1, 1, 1, 1)));
}
