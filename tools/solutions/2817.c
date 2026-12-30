//// h
/* Returns the smallest difference between two elements (all >= 1) whose indices are at least x (< n) apart. */
int min_absolute_difference(const int *nums, int n, int x);
//// v1
int min_absolute_difference(const int *nums, int n, int x) {
    int best = INT_MAX;
    for (int i = 0; i < n; i++) {
        for (int j = i + x; j < n; j++) best = imin(best, abs(nums[i] - nums[j]));
    }
    return best;
}
//// v2
/* Returns the index of the first of the sorted values that is at least v. */
static int lower_bound(const int *sorted, int n, int v) {
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (sorted[mid] < v) lo = mid + 1; else hi = mid;
    }
    return lo;
}

int min_absolute_difference(const int *nums, int n, int x) {
    int *allowed = xmalloc((size_t)n * sizeof *allowed), size = 0, best = INT_MAX;
    for (int i = x; i < n; i++) {
        int *at = allowed + lower_bound(allowed, size, nums[i - x]);
        memmove(at + 1, at, (size_t)(allowed + size++ - at) * sizeof *at);
        *at = nums[i - x];
        int above = lower_bound(allowed, size, nums[i]);
        if (above > 0) best = imin(best, nums[i] - allowed[above - 1]);
        if (above < size) best = imin(best, allowed[above] - nums[i]);
    }
    free(allowed);
    return best;
}
//// sub
to the set. Nearest => to the sorted array. Nearest
'sorted set' => 'sorted array'
Sorted set that lags behind => Sorted array that lags behind
Only add an element to the set once => Only add an element to a sorted array once
the `TreeSet` holds exactly => the sorted array holds exactly
or the smallest `>= nums[i]`. => or the smallest `>= nums[i]`; a binary search finds both.
**O(n log n)** — one insertion and two lookups per element. => **O(n²)** — an insertion shifts up to n values, which `memmove` does very fast; the searches take only O(n log n).
**O(n)** — the set. => **O(n)** — the sorted array.
//// test
TEST(examples) {
    CHECK_INT(0, min_absolute_difference(INTS(4, 3, 2, 4), 2));
    CHECK_INT(1, min_absolute_difference(INTS(5, 3, 2, 10, 15), 1));
    CHECK_INT(3, min_absolute_difference(INTS(1, 2, 3, 4), 3));
    CHECK_INT(0, min_absolute_difference(INTS(7), 0));
}
