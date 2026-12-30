//// h
/*
 * Taking a number x > 0 earns x points, but all x - 1 and x + 1 are deleted. Returns the largest possible number of points.
 */
int delete_and_earn(const int *nums, int n);
//// v1
/* Returns the most points with these d different values, which are sorted. */
static int best_from(const int *values, const int *points, int d) {
    if (d <= 0) return 0;
    int next = d > 1 && values[1] == values[0] + 1 ? 2 : 1;
    return imax(points[0] + best_from(values + next, points + next, d - next), best_from(values + 1, points + 1, d - 1));
}

int delete_and_earn(const int *nums, int n) {
    int *values = copy_ints(nums, n), *points = xcalloc((size_t)n, sizeof *points), d = 0;
    sort_ints(values, n);
    for (int i = 0; i < n; i++) {
        int x = values[i];
        if (d == 0 || values[d - 1] != x) values[d++] = x;
        points[d - 1] += x;
    }
    int best = best_from(values, points, d);
    free(values);
    free(points);
    return best;
}
//// v2
int delete_and_earn(const int *nums, int n) {
    int max = 0;
    for (int i = 0; i < n; i++) max = imax(max, nums[i]);
    int *points = xcalloc((size_t)max + 1, sizeof *points);
    for (int i = 0; i < n; i++) points[nums[i]] += nums[i];
    int skip = 0, best = 0; /* best without the previous value, best overall */
    for (int x = 0; x <= max; x++) {
        int take = skip + points[x];
        skip = best;
        best = imax(best, take);
    }
    free(points);
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(6, delete_and_earn(INTS(3, 4, 2)));
    CHECK_INT(9, delete_and_earn(INTS(2, 2, 3, 3, 3, 4)));
    CHECK_INT(18, delete_and_earn(INTS(1, 1, 1, 2, 4, 5, 5, 5, 6)));
    CHECK_INT(1, delete_and_earn(INTS(1)));
}
