//// h
/* Returns the largest sum of any choice of the numbers (all >= 1) that is a multiple of 3. */
int max_sum_div_three(const int *nums, int n);
//// v1
int max_sum_div_three(const int *nums, int n) {
    const int none = 100000;
    int small[3][2] = {{none, none}, {none, none}, {none, none}}, sum = 0; /* the two smallest per remainder */
    for (int i = 0; i < n; i++) {
        int *s = small[nums[i] % 3];
        sum += nums[i];
        if (nums[i] < s[0]) {
            s[1] = s[0];
            s[0] = nums[i];
        } else if (nums[i] < s[1]) {
            s[1] = nums[i];
        }
    }
    int r = sum % 3;
    if (r == 0) return sum;
    return imax(0, sum - imin(small[r][0], small[3 - r][0] + small[3 - r][1]));
}
//// v2
int max_sum_div_three(const int *nums, int n) {
    int best[3] = {0, INT_MIN / 2, INT_MIN / 2}; /* per remainder */
    for (int i = 0; i < n; i++) {
        int next[3];
        memcpy(next, best, sizeof next);
        for (int r = 0; r < 3; r++) {
            int to = (r + nums[i]) % 3;
            next[to] = imax(next[to], best[r] + nums[i]);
        }
        memcpy(best, next, sizeof best);
    }
    return best[0];
}
//// test
TEST(examples) {
    CHECK_INT(18, max_sum_div_three(INTS(3, 6, 5, 1, 8)));
    CHECK_INT(0, max_sum_div_three(INTS(4)));
    CHECK_INT(12, max_sum_div_three(INTS(1, 2, 3, 4, 4)));
    CHECK_INT(15, max_sum_div_three(INTS(2, 6, 2, 2, 7)));
}
