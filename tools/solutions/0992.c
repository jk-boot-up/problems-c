//// h
/* Returns the number of contiguous parts with exactly k different numbers. All numbers are from 1 to n. */
int subarrays_with_k_distinct(const int *nums, int n, int k);
//// v1
int subarrays_with_k_distinct(const int *nums, int n, int k) {
    int *seen = xcalloc((size_t)n + 1, sizeof *seen), total = 0; /* the last start, from 1 on, that has seen each number */
    for (int i = 0; i < n; i++) {
        int distinct = 0;
        for (int j = i; j < n; j++) {
            distinct += seen[nums[j]] != i + 1;
            seen[nums[j]] = i + 1;
            if (distinct > k) break;
            total += distinct == k;
        }
    }
    free(seen);
    return total;
}
//// v2
/* Returns the number of contiguous parts with at most k different numbers. */
static int at_most(const int *nums, int n, int k) {
    int *count = xcalloc((size_t)n + 1, sizeof *count), left = 0, distinct = 0, total = 0;
    for (int right = 0; right < n; right++) {
        distinct += count[nums[right]]++ == 0;
        while (distinct > k) distinct -= --count[nums[left++]] == 0;
        total += right - left + 1;
    }
    free(count);
    return total;
}

int subarrays_with_k_distinct(const int *nums, int n, int k) { return at_most(nums, n, k) - at_most(nums, n, k - 1); }
//// test
TEST(examples) {
    CHECK_INT(7, subarrays_with_k_distinct(INTS(1, 2, 1, 2, 3), 2));
    CHECK_INT(3, subarrays_with_k_distinct(INTS(1, 2, 1, 3, 4), 3));
    CHECK_INT(1, subarrays_with_k_distinct(INTS(1), 1));
    CHECK_INT(6, subarrays_with_k_distinct(INTS(2, 2, 2), 1));
}
