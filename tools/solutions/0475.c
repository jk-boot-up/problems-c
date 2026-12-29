//// h
/* Returns the smallest radius with which every house is warmed by a heater. The heaters may be sorted by the call. */
int find_radius(const int *houses, int m, const int *heaters, int n);
//// v1
int find_radius(const int *houses, int m, const int *heaters, int n) {
    int radius = 0;
    for (int i = 0; i < m; i++) {
        int nearest = INT_MAX;
        for (int j = 0; j < n; j++) nearest = imin(nearest, abs(heaters[j] - houses[i]));
        radius = imax(radius, nearest);
    }
    return radius;
}
//// v2
int find_radius(const int *houses, int m, const int *heaters, int n) {
    int *sorted = copy_ints(heaters, n), radius = 0;
    sort_ints(sorted, n);
    for (int i = 0; i < m; i++) {
        int lo = 0, hi = n; /* search the first heater that is not in front of the house */
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (sorted[mid] < houses[i]) lo = mid + 1; else hi = mid;
        }
        int left = lo > 0 ? houses[i] - sorted[lo - 1] : INT_MAX;
        int right = lo < n ? sorted[lo] - houses[i] : INT_MAX;
        radius = imax(radius, imin(left, right));
    }
    free(sorted);
    return radius;
}
//// v3
int find_radius(const int *houses, int m, const int *heaters, int n) {
    int *house = copy_ints(houses, m), *heater = copy_ints(heaters, n), radius = 0;
    sort_ints(house, m);
    sort_ints(heater, n);
    for (int i = 0, j = 0; i < m; i++) {
        while (j + 1 < n && abs(heater[j + 1] - house[i]) <= abs(heater[j] - house[i])) j++;
        radius = imax(radius, abs(heater[j] - house[i]));
    }
    free(house);
    free(heater);
    return radius;
}
//// sub
`Arrays.binarySearch` gives the position => A binary search gives the position
//// test
TEST(examples) {
    CHECK_INT(1, find_radius(INTS(1, 2, 3), INTS(2)));
    CHECK_INT(1, find_radius(INTS(1, 2, 3, 4), INTS(1, 4)));
    CHECK_INT(3, find_radius(INTS(1, 5), INTS(2)));
    CHECK_INT(0, find_radius(INTS(1, 2, 3), INTS(3, 2, 1)));
    CHECK_INT(9, find_radius(INTS(1, 10), INTS(10)));
}
