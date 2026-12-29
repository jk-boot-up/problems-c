//// h
/* Flower i blooms on day bloom_day[i]; a bouquet needs k neighbouring flowers. Returns the first day with m bouquets, or -1. */
int min_days(const int *bloom_day, int n, int m, int k);
//// v1
static int bouquets(const int *bloom_day, int n, int day, int k) {
    int made = 0, row = 0;
    for (int i = 0; i < n; i++) {
        row = bloom_day[i] <= day ? row + 1 : 0;
        if (row < k) continue;
        made++;
        row = 0;
    }
    return made;
}

int min_days(const int *bloom_day, int n, int m, int k) {
    int *days = copy_ints(bloom_day, n), result = -1;
    sort_ints(days, n);
    for (int i = 0; i < n && result < 0; i++) {
        if (bouquets(bloom_day, n, days[i], k) >= m) result = days[i];
    }
    free(days);
    return result;
}
//// v2
static int bouquets(const int *bloom_day, int n, int day, int k) {
    int made = 0, row = 0;
    for (int i = 0; i < n; i++) {
        row = bloom_day[i] <= day ? row + 1 : 0;
        if (row < k) continue;
        made++;
        row = 0;
    }
    return made;
}

int min_days(const int *bloom_day, int n, int m, int k) {
    if ((long long)m * k > n) return -1;
    int lo = INT_MAX, hi = 0;
    for (int i = 0; i < n; i++) {
        lo = imin(lo, bloom_day[i]);
        hi = imax(hi, bloom_day[i]);
    }
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (bouquets(bloom_day, n, mid, k) >= m) hi = mid; else lo = mid + 1;
    }
    return lo;
}
//// test
TEST(examples) {
    CHECK_INT(3, min_days(INTS(1, 10, 3, 10, 2), 3, 1));
    CHECK_INT(-1, min_days(INTS(1, 10, 3, 10, 2), 3, 2));
    CHECK_INT(12, min_days(INTS(7, 7, 7, 7, 12, 7, 7), 2, 3));
    CHECK_INT(1000000000, min_days(INTS(1000000000, 1000000000), 1, 1));
}
