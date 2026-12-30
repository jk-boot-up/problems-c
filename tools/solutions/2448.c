//// h
/* Changing nums[i] (>= 1) by 1 costs cost[i]. Returns the lowest cost to make all n numbers equal. */
long long min_cost(const int *nums, const int *cost, int n);
//// v1
long long min_cost(const int *nums, const int *cost, int n) {
    long long best = LLONG_MAX;
    for (int t = 0; t < n; t++) {
        long long total = 0;
        for (int i = 0; i < n; i++) total += (long long)abs(nums[i] - nums[t]) * cost[i];
        best = lmin(best, total);
    }
    return best;
}
//// v2
static long long total(const int *nums, const int *cost, int n, int target) {
    long long sum = 0;
    for (int i = 0; i < n; i++) sum += (long long)abs(nums[i] - target) * cost[i];
    return sum;
}

long long min_cost(const int *nums, const int *cost, int n) {
    int lo = INT_MAX, hi = 0;
    for (int i = 0; i < n; i++) {
        lo = imin(lo, nums[i]);
        hi = imax(hi, nums[i]);
    }
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (total(nums, cost, n, mid) > total(nums, cost, n, mid + 1)) lo = mid + 1; else hi = mid;
    }
    return total(nums, cost, n, lo);
}
//// v3
long long min_cost(const int *nums, const int *cost, int n) {
    int (*items)[2] = xmalloc((size_t)n * sizeof *items); /* {number, cost} */
    long long weight = 0, left = 0, total = 0;
    for (int i = 0; i < n; i++) {
        items[i][0] = nums[i];
        items[i][1] = cost[i];
        weight += cost[i];
    }
    qsort(items, (size_t)n, sizeof *items, cmp_first);
    int median = 0;
    for (; 2 * (left + items[median][1]) < weight; median++) left += items[median][1];
    for (int i = 0; i < n; i++) total += (long long)abs(items[i][0] - items[median][0]) * items[i][1];
    free(items);
    return total;
}
//// test
TEST(examples) {
    CHECK_INT(8, min_cost((int[]){1, 3, 5, 2}, (int[]){2, 3, 1, 14}, 4));
    CHECK_INT(0, min_cost((int[]){2, 2, 2, 2, 2}, (int[]){4, 2, 8, 1, 3}, 5));
    CHECK_INT(999999000000, min_cost((int[]){1, 1000000}, (int[]){1000000, 1000000}, 2));
}
