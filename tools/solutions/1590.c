//// h
/*
 * Returns the length of the shortest contiguous part (it can be empty, but not the whole array) after whose removal the sum
 * is divisible by p, or -1.
 */
int min_subarray(const int *nums, int n, int p);
//// v1
int min_subarray(const int *nums, int n, int p) {
    long long total = 0;
    for (int i = 0; i < n; i++) total += nums[i];
    if (total % p == 0) return 0;
    for (int length = 1; length < n; length++) {
        long long part = 0;
        for (int i = 0; i < n; i++) {
            part += nums[i];
            if (i >= length) part -= nums[i - length];
            if (i >= length - 1 && (total - part) % p == 0) return length;
        }
    }
    return -1;
}
//// v2
int min_subarray(const int *nums, int n, int p) {
    long long target = 0, prefix = 0; /* remainders */
    for (int i = 0; i < n; i++) target = (target + nums[i]) % p;
    if (target == 0) return 0;
    HashMap last = {0}; /* remainder of a prefix -> index of its last number */
    int best = n;
    map_put(&last, 0, -1);
    for (int i = 0; i < n; i++) {
        prefix = (prefix + nums[i]) % p;
        const long long *before = map_find(&last, (prefix - target + p) % p);
        if (before) best = imin(best, i - (int)*before);
        map_put(&last, prefix, i);
    }
    map_free(&last);
    return best == n ? -1 : best;
}
//// test
TEST(examples) {
    CHECK_INT(1, min_subarray(INTS(3, 1, 4, 2), 6));
    CHECK_INT(2, min_subarray(INTS(6, 3, 5, 2), 9));
    CHECK_INT(0, min_subarray(INTS(1, 2, 3), 3));
    CHECK_INT(-1, min_subarray(INTS(1, 2, 3), 7));
    CHECK_INT(0, min_subarray(INTS(1000000000, 1000000000, 1000000000), 3));
}
