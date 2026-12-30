//// h
/* Splits the n numbers (an even count, all >= 1) into pairs. Returns the smallest possible value of the largest pair sum. */
int min_pair_sum(const int *nums, int n);
//// v1
int min_pair_sum(const int *nums, int n) {
    int max = 0, worst = 0;
    for (int i = 0; i < n; i++) max = imax(max, nums[i]);
    int *count = xcalloc((size_t)max + 1, sizeof *count);
    for (int i = 0; i < n; i++) count[nums[i]]++;
    for (int lo = 0, hi = max; lo <= hi;) {
        if (count[lo] == 0) {
            lo++;
        } else if (count[hi] == 0) {
            hi--;
        } else {
            int pairs = lo == hi ? count[lo] : imin(count[lo], count[hi]);
            worst = imax(worst, lo + hi);
            count[lo] -= pairs;
            if (lo != hi) count[hi] -= pairs;
        }
    }
    free(count);
    return worst;
}
//// v2
int min_pair_sum(const int *nums, int n) {
    int *sorted = copy_ints(nums, n), worst = 0;
    sort_ints(sorted, n);
    for (int i = 0, j = n - 1; i < j; i++, j--) worst = imax(worst, sorted[i] + sorted[j]);
    free(sorted);
    return worst;
}
//// test
TEST(examples) {
    CHECK_INT(7, min_pair_sum(INTS(3, 5, 2, 3)));
    CHECK_INT(8, min_pair_sum(INTS(3, 5, 4, 2, 4, 6)));
    CHECK_INT(2, min_pair_sum(INTS(1, 1)));
}
