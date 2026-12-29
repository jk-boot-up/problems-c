//// h
/* Stores the first and last index of target in the sorted nums in out, or -1 twice if it is absent. */
void search_range(const int *nums, int n, int target, int out[2]);
//// v1
void search_range(const int *nums, int n, int target, int out[2]) {
    out[0] = out[1] = -1;
    for (int i = 0; i < n; i++) {
        if (nums[i] != target) continue;
        if (out[0] < 0) out[0] = i;
        out[1] = i;
    }
}
//// v2
/* First index whose value is at least x, or n. */
static int lower(const int *nums, int n, long long x) {
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] < x) lo = mid + 1; else hi = mid;
    }
    return lo;
}

void search_range(const int *nums, int n, int target, int out[2]) {
    int first = lower(nums, n, target);
    bool present = first < n && nums[first] == target;
    out[0] = present ? first : -1;
    out[1] = present ? lower(nums, n, (long long)target + 1) - 1 : -1;
}
//// test
TEST(present) {
    int out[2];
    search_range(INTS(5, 7, 7, 8, 8, 10), 8, out);
    CHECK_ARR(out, 2, 3, 4);
}

TEST(absent) {
    int out[2];
    search_range(INTS(5, 7, 7, 8, 8, 10), 6, out);
    CHECK_ARR(out, 2, -1, -1);
    search_range(NULL, 0, 0, out);
    CHECK_ARR(out, 2, -1, -1);
}

TEST(max_value) {
    int out[2];
    search_range(INTS(2147483647, 2147483647), 2147483647, out);
    CHECK_ARR(out, 2, 0, 1);
}
