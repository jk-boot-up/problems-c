//// h
/* Puts m >= 2 balls at m of the n different positions. Returns the largest possible value of the smallest distance. */
int max_distance(const int *position, int n, int m);
//// v1
int max_distance(const int *position, int n, int m) {
    int *sorted = copy_ints(position, n);
    sort_ints(sorted, n);
    for (int d = (sorted[n - 1] - sorted[0]) / (m - 1);; d--) {
        int placed = 1, last = sorted[0];
        for (int i = 1; i < n; i++) {
            if (sorted[i] - last < d) continue;
            placed++;
            last = sorted[i];
        }
        if (placed < m) continue;
        free(sorted);
        return d;
    }
}
//// v2
static bool fits(const int *sorted, int n, int m, int distance) {
    int placed = 1, last = sorted[0];
    for (int i = 1; i < n; i++) {
        if (sorted[i] - last < distance) continue;
        placed++;
        last = sorted[i];
    }
    return placed >= m;
}

int max_distance(const int *position, int n, int m) {
    int *sorted = copy_ints(position, n);
    sort_ints(sorted, n);
    int lo = 1, hi = (sorted[n - 1] - sorted[0]) / (m - 1);
    while (lo < hi) {
        int mid = lo + (hi - lo + 1) / 2;
        if (fits(sorted, n, m, mid)) lo = mid; else hi = mid - 1;
    }
    free(sorted);
    return lo;
}
//// test
TEST(examples) {
    CHECK_INT(3, max_distance(INTS(1, 2, 3, 4, 7), 3));
    CHECK_INT(999999999, max_distance(INTS(5, 4, 3, 2, 1, 1000000000), 2));
    CHECK_INT(1, max_distance(INTS(1, 2, 3), 3));
    CHECK_INT(5, max_distance(INTS(79, 74, 57, 22), 4));
}
