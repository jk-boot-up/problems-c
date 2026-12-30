//// h
/* Returns whether the numbers (all >= 1) can be split into k groups with equal sums. */
bool can_partition_k_subsets(const int *nums, int n, int k);
//// v1
static bool place(const int *nums, int i, int *bucket, int k, int target) {
    if (i < 0) return true;
    for (int b = 0; b < k; b++) {
        if (bucket[b] + nums[i] > target || (b > 0 && bucket[b] == bucket[b - 1])) continue;
        bucket[b] += nums[i];
        if (place(nums, i - 1, bucket, k, target)) return true;
        bucket[b] -= nums[i];
    }
    return false;
}

bool can_partition_k_subsets(const int *nums, int n, int k) {
    int sum = 0;
    for (int i = 0; i < n; i++) sum += nums[i];
    if (sum % k != 0) return false;
    int *sorted = copy_ints(nums, n), *bucket = xcalloc((size_t)k, sizeof *bucket);
    sort_ints(sorted, n);
    bool possible = place(sorted, n - 1, bucket, k, sum / k);
    free(sorted);
    free(bucket);
    return possible;
}
//// v2
bool can_partition_k_subsets(const int *nums, int n, int k) {
    int sum = 0, all = (1 << n) - 1;
    for (int i = 0; i < n; i++) sum += nums[i];
    if (sum % k != 0) return false;
    int target = sum / k, *fill = xmalloc(((size_t)all + 1) * sizeof *fill); /* sum in the open group, or -1 */
    for (int mask = 0; mask <= all; mask++) fill[mask] = mask == 0 ? 0 : -1;
    for (int mask = 0; mask < all; mask++) {
        if (fill[mask] < 0) continue;
        for (int i = 0; i < n; i++) {
            if ((mask >> i & 1) || fill[mask] + nums[i] > target) continue;
            fill[mask | 1 << i] = (fill[mask] + nums[i]) % target;
        }
    }
    bool possible = fill[all] == 0;
    free(fill);
    return possible;
}
//// test
TEST(examples) {
    CHECK(can_partition_k_subsets(INTS(4, 3, 2, 3, 5, 2, 1), 4));
    CHECK(!can_partition_k_subsets(INTS(1, 2, 3, 4), 3));
    CHECK(can_partition_k_subsets(INTS(2, 2, 2, 2), 2));
    CHECK(!can_partition_k_subsets(INTS(1, 1, 1, 6), 3));
    CHECK(can_partition_k_subsets(INTS(5), 1));
}
