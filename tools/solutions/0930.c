//// h
/* nums contains only 0 and 1. Returns the number of contiguous parts with the sum goal. */
int num_subarrays_with_sum(const int *nums, int n, int goal);
//// v1
int num_subarrays_with_sum(const int *nums, int n, int goal) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        int sum = 0;
        for (int j = i; j < n && sum <= goal; j++) {
            sum += nums[j];
            count += sum == goal;
        }
    }
    return count;
}
//// v2
int num_subarrays_with_sum(const int *nums, int n, int goal) {
    int *seen = xcalloc((size_t)n + 1, sizeof *seen), sum = 0, count = 0; /* beginnings per sum */
    seen[0] = 1;
    for (int i = 0; i < n; i++) {
        sum += nums[i];
        if (sum >= goal) count += seen[sum - goal];
        seen[sum]++;
    }
    free(seen);
    return count;
}
//// v3
/* Returns the number of contiguous parts with a sum of at most k. */
static int at_most(const int *nums, int n, int k) {
    if (k < 0) return 0;
    int count = 0, sum = 0;
    for (int from = 0, to = 0; to < n; to++) {
        sum += nums[to];
        while (sum > k) sum -= nums[from++];
        count += to - from + 1;
    }
    return count;
}

int num_subarrays_with_sum(const int *nums, int n, int goal) {
    return at_most(nums, n, goal) - at_most(nums, n, goal - 1);
}
//// test
TEST(examples) {
    CHECK_INT(4, num_subarrays_with_sum(INTS(1, 0, 1, 0, 1), 2));
    CHECK_INT(15, num_subarrays_with_sum(INTS(0, 0, 0, 0, 0), 0));
    CHECK_INT(0, num_subarrays_with_sum(INTS(0, 0), 1));
    CHECK_INT(4, num_subarrays_with_sum(INTS(0, 1, 0, 0), 0));
}
