//// h
/* Returns whether two numbers differ by at most value_diff while their indices differ by 1 to index_diff. */
bool contains_nearby_almost_duplicate(const int *nums, int n, int index_diff, int value_diff);
//// v1
bool contains_nearby_almost_duplicate(const int *nums, int n, int index_diff, int value_diff) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n && j - i <= index_diff; j++) {
            if (llabs((long long)nums[i] - nums[j]) <= value_diff) return true;
        }
    }
    return false;
}
//// v2
/* Index of the first number that is at least x. */
static int lower_bound(const int *a, int n, long long x) {
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] < x) lo = mid + 1; else hi = mid;
    }
    return lo;
}

bool contains_nearby_almost_duplicate(const int *nums, int n, int index_diff, int value_diff) {
    int *window = xmalloc(((size_t)n + 1) * sizeof *window), size = 0; /* sorted */
    bool found = false;
    for (int i = 0; i < n && !found; i++) {
        long long x = nums[i];
        int near = lower_bound(window, size, x - value_diff);
        found = near < size && window[near] <= x + value_diff;
        int at = lower_bound(window, size, x);
        memmove(window + at + 1, window + at, (size_t)(size++ - at) * sizeof *window);
        window[at] = nums[i];
        if (i < index_diff) continue;
        at = lower_bound(window, size, nums[i - index_diff]);
        memmove(window + at, window + at + 1, (size_t)(--size - at) * sizeof *window);
    }
    free(window);
    return found;
}
//// v3
/* Division that rounds down for negative numbers, too. */
static long long floor_div(long long a, long long b) { return a / b - (a % b < 0); }

bool contains_nearby_almost_duplicate(const int *nums, int n, int index_diff, int value_diff) {
    long long width = (long long)value_diff + 1;
    HashMap buckets = {0}; /* bucket number -> its only value in the window */
    bool found = false;
    for (int i = 0; i < n && !found; i++) {
        long long x = nums[i], id = floor_div(x, width);
        const long long *below = map_find(&buckets, id - 1), *above = map_find(&buckets, id + 1);
        found = map_has(&buckets, id) || (below && x - *below <= value_diff) || (above && *above - x <= value_diff);
        map_put(&buckets, id, x);
        if (i >= index_diff) map_remove(&buckets, floor_div(nums[i - index_diff], width));
    }
    map_free(&buckets);
    return found;
}
//// test
TEST(examples) {
    CHECK(contains_nearby_almost_duplicate(INTS(1, 2, 3, 1), 3, 0));
    CHECK(!contains_nearby_almost_duplicate(INTS(1, 5, 9, 1, 5, 9), 2, 3));
    CHECK(contains_nearby_almost_duplicate(INTS(1, 0, 1, 1), 1, 2));
}

TEST(negatives_and_extremes) {
    CHECK(!contains_nearby_almost_duplicate(INTS(-3, 3), 2, 4));
    CHECK(contains_nearby_almost_duplicate(INTS(-3, 3), 2, 6));
    CHECK(!contains_nearby_almost_duplicate(INTS(INT_MIN, INT_MAX), 1, INT_MAX));
    CHECK(contains_nearby_almost_duplicate(INTS(-1, -1), 1, 0));
}

TEST(window_limit) {
    CHECK(!contains_nearby_almost_duplicate(INTS(1, 2, 3, 1), 2, 0));
    CHECK(contains_nearby_almost_duplicate(INTS(8, 7, 15, 1, 6, 1, 9, 15), 1, 3));
}
//// sub
**Balanced BST window.** Hold the last `indexDiff` values in a `TreeSet`. For the new value `v`, `ceiling(v - valueDiff)` is the smallest => **Sorted window.** Hold the last `indexDiff` values in a sorted array. For the new value `v`, a binary search for `v - valueDiff` finds the smallest
one ordered lookup, insert and delete per element. => three binary searches per element; `memmove` also shifts up to `k` entries, which is fast in practice but O(n · k) in the worst case.
