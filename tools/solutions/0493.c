//// h
/* Returns the number of pairs i < j with nums[i] > 2 * nums[j]. */
int reverse_pairs(const int *nums, int n);
//// v1
int reverse_pairs(const int *nums, int n) {
    int pairs = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) pairs += nums[i] > 2LL * nums[j];
    }
    return pairs;
}
//// v2
/* Returns how many of the sorted values are at most x. */
static int count_up_to(const int *sorted, int n, long long x) {
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (sorted[mid] > x) hi = mid; else lo = mid + 1;
    }
    return lo;
}

static int sum(const int *tree, int i) {
    int s = 0;
    for (; i > 0; i -= i & -i) s += tree[i];
    return s;
}

int reverse_pairs(const int *nums, int n) {
    int *sorted = copy_ints(nums, n), *tree = xcalloc((size_t)n + 1, sizeof *tree), pairs = 0;
    sort_ints(sorted, n);
    for (int j = 0; j < n; j++) {
        pairs += j - sum(tree, count_up_to(sorted, n, 2LL * nums[j]));
        for (int i = count_up_to(sorted, n, nums[j] - 1LL) + 1; i <= n; i += i & -i) tree[i]++;
    }
    free(sorted);
    free(tree);
    return pairs;
}
//// v3
/* Sorts a[from] to a[to - 1] and returns the pairs in it. */
static int sort(int *a, int *buffer, int from, int to) {
    if (to - from < 2) return 0;
    int mid = from + (to - from) / 2;
    int pairs = sort(a, buffer, from, mid) + sort(a, buffer, mid, to);
    for (int i = from, j = mid; i < mid; i++) {
        while (j < to && a[i] > 2LL * a[j]) j++;
        pairs += j - mid;
    }
    for (int k = from, i = from, j = mid; k < to; k++) buffer[k] = j == to || (i < mid && a[i] <= a[j]) ? a[i++] : a[j++];
    memcpy(a + from, buffer + from, (size_t)(to - from) * sizeof *a);
    return pairs;
}

int reverse_pairs(const int *nums, int n) {
    int *a = copy_ints(nums, n), *buffer = xmalloc((size_t)n * sizeof *buffer);
    int pairs = sort(a, buffer, 0, n);
    free(a);
    free(buffer);
    return pairs;
}
//// test
TEST(examples) {
    CHECK_INT(2, reverse_pairs(INTS(1, 3, 2, 3, 1)));
    CHECK_INT(3, reverse_pairs(INTS(2, 4, 3, 5, 1)));
    CHECK_INT(0, reverse_pairs(INTS(2147483647, 2147483647, 2147483647)));
    CHECK_INT(1, reverse_pairs(INTS(-5, -5)));
    CHECK_INT(0, reverse_pairs(INTS(7)));
}
