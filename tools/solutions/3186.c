//// h
/*
 * Each spell can be cast once. After one with damage d, none with damage d - 2, d - 1, d + 1 or d + 2 can be cast. Returns
 * the largest total damage.
 */
long long maximum_total_damage(const int *power, int n);
//// v1
long long maximum_total_damage(const int *power, int n) {
    int *sorted = copy_ints(power, n), *values = xmalloc((size_t)n * sizeof *values), size = 0; /* the different values */
    long long *best = xcalloc((size_t)n + 1, sizeof *best); /* best[k]: with the first k values */
    sort_ints(sorted, n);
    for (int i = 0, j; i < n; i = j) {
        int d = sorted[i];
        for (j = i; j < n && sorted[j] == d;) j++;
        int lo = 0, hi = size; /* search the number of values up to d - 3 */
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (values[mid] <= d - 3) lo = mid + 1; else hi = mid;
        }
        values[size++] = d;
        best[size] = lmax(best[size - 1], best[lo] + (long long)(j - i) * d);
    }
    long long result = best[size];
    free(sorted);
    free(values);
    free(best);
    return result;
}
//// v2
long long maximum_total_damage(const int *power, int n) {
    int *sorted = copy_ints(power, n);
    long long *best = xcalloc((size_t)n + 1, sizeof *best); /* best[i]: with the first i spells */
    sort_ints(sorted, n);
    for (int i = 0, allowed = 0, j; i < n; i = j) {
        for (j = i; j < n && sorted[j] == sorted[i];) j++;
        while (sorted[allowed] < sorted[i] - 2) allowed++;
        best[j] = lmax(best[i], best[allowed] + (long long)(j - i) * sorted[i]);
        for (int k = i + 1; k < j; k++) best[k] = best[i];
    }
    long long result = best[n];
    free(sorted);
    free(best);
    return result;
}
//// sub
Sorted map with a search => Different values with a binary search
Keep the best result for each value in a TreeMap and search the last allowed one. => Keep the best result for each different value and search the last allowed one.
**floorEntry.** A `TreeMap` counts the copies. A second one stores the best total up to each value; `floorEntry(d - 3)` finds the last value that does not conflict. => **Two arrays.** Sorting brings the copies together. One array holds the different values, the other one the best total up to each of them. A binary search for `d - 3` finds the last value that does not conflict.
tree operations. => sorting, and a search per different value.
two maps. => the sorted copy and two arrays.
//// test
TEST(examples) {
    CHECK_INT(6, maximum_total_damage(INTS(1, 1, 3, 4)));
    CHECK_INT(13, maximum_total_damage(INTS(7, 1, 6, 6)));
    CHECK_INT(3000000000, maximum_total_damage(INTS(1000000000, 1000000000, 1000000000)));
    CHECK_INT(26, maximum_total_damage(INTS(5, 9, 2, 10, 2, 1, 6, 6, 3)));
}
