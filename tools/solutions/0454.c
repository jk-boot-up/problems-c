//// h
/* Each array holds n numbers. Returns in how many ways one number of each array can be chosen so that the sum is 0. */
int four_sum_count(const int *nums1, const int *nums2, const int *nums3, const int *nums4, int n);
//// v1
int four_sum_count(const int *nums1, const int *nums2, const int *nums3, const int *nums4, int n) {
    int count = 0;
    for (int a = 0; a < n; a++) {
        for (int b = 0; b < n; b++) {
            for (int c = 0; c < n; c++) {
                for (int d = 0; d < n; d++) count += nums1[a] + nums2[b] + nums3[c] + nums4[d] == 0;
            }
        }
    }
    return count;
}
//// v2
int four_sum_count(const int *nums1, const int *nums2, const int *nums3, const int *nums4, int n) {
    HashMap pairs = {0}; /* sum of the first two numbers -> number of ways */
    for (int a = 0; a < n; a++) {
        for (int b = 0; b < n; b++) ++*map_at(&pairs, nums1[a] + nums2[b]);
    }
    long long count = 0;
    for (int c = 0; c < n; c++) {
        for (int d = 0; d < n; d++) count += map_get(&pairs, -(nums3[c] + nums4[d]), 0);
    }
    map_free(&pairs);
    return (int)count;
}
//// test
TEST(examples) {
    int zeros[] = {0, 0}, one[] = {1};
    CHECK_INT(2, four_sum_count((int[]){1, 2}, (int[]){-2, -1}, (int[]){-1, 2}, (int[]){0, 2}, 2));
    CHECK_INT(1, four_sum_count(zeros, zeros, zeros, zeros, 1));
    CHECK_INT(16, four_sum_count(zeros, zeros, zeros, zeros, 2));
    CHECK_INT(0, four_sum_count(one, one, one, one, 1));
}
