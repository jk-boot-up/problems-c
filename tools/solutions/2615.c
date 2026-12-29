//// h
/* Writes to out[i] the sum of the distances |i - j| to all other j with nums[j] == nums[i]. */
void distance(const int *nums, int n, long long *out);
//// v1
void distance(const int *nums, int n, long long *out) {
    memset(out, 0, (size_t)n * sizeof *out);
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (nums[i] != nums[j]) continue;
            out[i] += j - i;
            out[j] += j - i;
        }
    }
}
//// v2
void distance(const int *nums, int n, long long *out) {
    memset(out, 0, (size_t)n * sizeof *out);
    for (int side = 0; side < 2; side++) {
        HashMap counts = {0}, sums = {0}; /* number of the indices seen with each value, and their sum */
        for (int k = 0; k < n; k++) {
            int i = side == 0 ? k : n - 1 - k;
            long long *count = map_at(&counts, nums[i]), *sum = map_at(&sums, nums[i]);
            out[i] += llabs(*count * i - *sum);
            ++*count;
            *sum += i;
        }
        map_free(&counts);
        map_free(&sums);
    }
}
//// test
static void check(const int *expected, const int *nums, int n) {
    long long out[8];
    distance(nums, n, out);
    for (int i = 0; i < n; i++) CHECK_INT(expected[i], out[i]);
}

TEST(examples) {
    check((int[]){5, 0, 3, 4, 0}, INTS(1, 3, 1, 1, 2));
    check((int[]){0, 0, 0}, INTS(0, 5, 3));
    check((int[]){3, 2, 3}, INTS(4, 4, 4));
}
