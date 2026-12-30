//// h
/*
 * Returns how many non-empty subsequences have a minimum and a maximum (up to 1,000,000 each) with a sum of at most target,
 * modulo 1,000,000,007.
 */
int num_subseq(const int *nums, int n, int target);
//// v1
#define MOD 1000000007

int num_subseq(const int *nums, int n, int target) {
    int *a = copy_ints(nums, n);
    sort_ints(a, n);
    long long total = 0;
    for (int i = 0; i < n && 2 * a[i] <= target; i++) { /* a[i] is the minimum */
        long long ways = 1;
        for (int j = i + 1; j < n && a[i] + a[j] <= target; j++) ways = 2 * ways % MOD;
        total += ways;
    }
    free(a);
    return (int)(total % MOD);
}
//// v2
#define MOD 1000000007

int num_subseq(const int *nums, int n, int target) {
    int *a = copy_ints(nums, n), lo = 0, hi = n - 1;
    long long *power = xmalloc((size_t)n * sizeof *power), count = 0; /* power[i] = 2^i */
    sort_ints(a, n);
    power[0] = 1;
    for (int i = 1; i < n; i++) power[i] = power[i - 1] * 2 % MOD;
    while (lo <= hi) {
        if (a[lo] + a[hi] <= target) {
            count = (count + power[hi - lo]) % MOD;
            lo++;
        } else {
            hi--;
        }
    }
    free(a);
    free(power);
    return (int)count;
}
//// test
TEST(examples) {
    CHECK_INT(4, num_subseq(INTS(3, 5, 6, 7), 9));
    CHECK_INT(6, num_subseq(INTS(3, 3, 6, 8), 10));
    CHECK_INT(61, num_subseq(INTS(2, 3, 3, 4, 6, 7), 12));
    CHECK_INT(0, num_subseq(INTS(5), 9));
}

TEST(large_result_is_reduced) {
    int ones[100];
    long long expected = 1;
    for (int i = 0; i < 100; i++) {
        ones[i] = 1;
        expected = expected * 2 % 1000000007;
    }
    CHECK_INT(expected - 1, num_subseq(ones, 100, 2));
}
