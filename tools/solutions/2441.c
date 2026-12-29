//// h
/* Returns the largest k > 0 for which both k and -k occur, or -1. No number is 0. */
int find_max_k(const int *nums, int n);
//// v1
int find_max_k(const int *nums, int n) {
    int best = -1;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (nums[i] + nums[j] == 0) best = imax(best, abs(nums[i]));
        }
    }
    return best;
}
//// v2
int find_max_k(const int *nums, int n) {
    int *sorted = copy_ints(nums, n), left = 0, right = n - 1;
    sort_ints(sorted, n);
    while (left < right && sorted[left] + sorted[right] != 0) {
        if (sorted[left] + sorted[right] < 0) left++; else right--;
    }
    int result = left < right ? sorted[right] : -1;
    free(sorted);
    return result;
}
//// v3
int find_max_k(const int *nums, int n) {
    HashMap seen = {0};
    int best = -1;
    for (int i = 0; i < n; i++) {
        if (map_has(&seen, -nums[i])) best = imax(best, abs(nums[i]));
        map_add(&seen, nums[i]);
    }
    map_free(&seen);
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(3, find_max_k(INTS(-1, 2, -3, 3)));
    CHECK_INT(7, find_max_k(INTS(-1, 10, 6, 7, -7, 1)));
    CHECK_INT(-1, find_max_k(INTS(-10, 8, 6, 7, -2, -3)));
    CHECK_INT(1, find_max_k(INTS(1, 1, -1)));
}
