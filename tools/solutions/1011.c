//// h
/* Packages are shipped in the given order. Returns the smallest capacity with which all n are shipped within days. */
int ship_within_days(const int *weights, int n, int days);
//// v1
static int days_needed(const int *weights, int n, int capacity) {
    int days = 1, load = 0;
    for (int i = 0; i < n; i++) {
        if (load + weights[i] > capacity) {
            days++;
            load = 0;
        }
        load += weights[i];
    }
    return days;
}

int ship_within_days(const int *weights, int n, int days) {
    int capacity = 0;
    for (int i = 0; i < n; i++) capacity = imax(capacity, weights[i]);
    while (days_needed(weights, n, capacity) > days) capacity++;
    return capacity;
}
//// v2
static int days_needed(const int *weights, int n, int capacity) {
    int days = 1, load = 0;
    for (int i = 0; i < n; i++) {
        if (load + weights[i] > capacity) {
            days++;
            load = 0;
        }
        load += weights[i];
    }
    return days;
}

int ship_within_days(const int *weights, int n, int days) {
    int lo = 0, hi = 0;
    for (int i = 0; i < n; i++) {
        lo = imax(lo, weights[i]);
        hi += weights[i];
    }
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (days_needed(weights, n, mid) <= days) hi = mid; else lo = mid + 1;
    }
    return lo;
}
//// test
TEST(examples) {
    CHECK_INT(15, ship_within_days(INTS(1, 2, 3, 4, 5, 6, 7, 8, 9, 10), 5));
    CHECK_INT(6, ship_within_days(INTS(3, 2, 2, 4, 1, 4), 3));
    CHECK_INT(3, ship_within_days(INTS(1, 2, 3, 1, 1), 4));
    CHECK_INT(9, ship_within_days(INTS(9), 1));
}
