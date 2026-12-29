//// h
/* nums is sorted. Returns the number of positive or of negative numbers, whichever is larger. */
int maximum_count(const int *nums, int n);
//// v1
int maximum_count(const int *nums, int n) {
    int positive = 0, negative = 0;
    for (int i = 0; i < n; i++) {
        positive += nums[i] > 0;
        negative += nums[i] < 0;
    }
    return imax(positive, negative);
}
//// v2
static int first_at_least(const int *nums, int n, int target) {
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] >= target) hi = mid; else lo = mid + 1;
    }
    return lo;
}

int maximum_count(const int *nums, int n) { return imax(first_at_least(nums, n, 0), n - first_at_least(nums, n, 1)); }
//// test
TEST(examples) {
    CHECK_INT(3, maximum_count(INTS(-2, -1, -1, 1, 2, 3)));
    CHECK_INT(3, maximum_count(INTS(-3, -2, -1, 0, 0, 1, 2)));
    CHECK_INT(4, maximum_count(INTS(5, 20, 66, 1314)));
    CHECK_INT(0, maximum_count(INTS(0, 0)));
}
