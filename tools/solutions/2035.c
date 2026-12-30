//// h
/* Splits the count numbers (an even count, at most 30) into two halves and returns the smallest difference of their sums. */
int minimum_difference(const int *nums, int count);
//// v1
static int choose(const int *nums, int left, int plus, int minus, int difference) {
    if (left == 0) return abs(difference);
    int best = INT_MAX;
    if (plus > 0) best = choose(nums + 1, left - 1, plus - 1, minus, difference + *nums);
    if (minus > 0) best = imin(best, choose(nums + 1, left - 1, plus, minus - 1, difference - *nums));
    return best;
}

int minimum_difference(const int *nums, int count) {
    return choose(nums, count, count / 2, count / 2, 0);
}
//// v2
/* Returns n + 1 lists: list k holds the sums of all choices of k of the n numbers, sorted. */
static Vec *sums(const int *nums, int n) {
    Vec *by_size = xcalloc((size_t)n + 1, sizeof *by_size);
    int *sum = xcalloc((size_t)1 << n, sizeof *sum), *size = xcalloc((size_t)1 << n, sizeof *size); /* of each set of bits */
    vec_push(&by_size[0], 0);
    for (int bit = 0; bit < n; bit++) {
        for (int rest = 0; rest < 1 << bit; rest++) {
            int set = 1 << bit | rest;
            sum[set] = sum[rest] + nums[bit];
            size[set] = size[rest] + 1;
            vec_push(&by_size[size[set]], sum[set]);
        }
    }
    for (int k = 0; k <= n; k++) sort_ints(by_size[k].data, by_size[k].len);
    free(sum);
    free(size);
    return by_size;
}

int minimum_difference(const int *nums, int count) {
    int n = count / 2, total = 0, best = INT_MAX;
    for (int i = 0; i < count; i++) total += nums[i];
    Vec *left = sums(nums, n), *right = sums(nums + n, n);
    for (int k = 0; k <= n; k++) {
        const Vec *a = &left[k], *b = &right[n - k];
        for (int i = 0, j = b->len - 1; i < a->len && j >= 0;) {
            int difference = 2 * (a->data[i] + b->data[j]) - total;
            best = imin(best, abs(difference));
            if (difference < 0) i++; else j--;
        }
    }
    for (int k = 0; k <= n; k++) {
        vec_free(&left[k]);
        vec_free(&right[k]);
    }
    free(left);
    free(right);
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(2, minimum_difference(INTS(3, 9, 7, 3)));
    CHECK_INT(72, minimum_difference(INTS(-36, 36)));
    CHECK_INT(0, minimum_difference(INTS(2, -1, 0, 4, -2, -9)));
    CHECK_INT(1, minimum_difference(INTS(1, 2, 3, 4, 5, 6, 7, 8, 9, 10)));
}
