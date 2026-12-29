//// h
/* Returns how many of the m numbers in arr1 differ by more than d from every one of the n numbers in arr2. */
int find_the_distance_value(const int *arr1, int m, const int *arr2, int n, int d);
//// v1
int find_the_distance_value(const int *arr1, int m, const int *arr2, int n, int d) {
    int count = 0;
    for (int i = 0; i < m; i++) {
        int j = 0;
        while (j < n && abs(arr1[i] - arr2[j]) > d) j++;
        count += j == n;
    }
    return count;
}
//// v2
int find_the_distance_value(const int *arr1, int m, const int *arr2, int n, int d) {
    int *sorted = copy_ints(arr2, n), count = 0;
    sort_ints(sorted, n);
    for (int i = 0; i < m; i++) {
        int lo = 0, hi = n;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (sorted[mid] >= arr1[i] - d) hi = mid; else lo = mid + 1;
        }
        count += lo == n || sorted[lo] > arr1[i] + d;
    }
    free(sorted);
    return count;
}
//// test
TEST(examples) {
    CHECK_INT(2, find_the_distance_value(INTS(4, 5, 8), INTS(10, 9, 1, 8), 2));
    CHECK_INT(2, find_the_distance_value(INTS(1, 4, 2, 3), INTS(-4, -3, 6, 10, 20, 30), 3));
    CHECK_INT(1, find_the_distance_value(INTS(2, 1, 100, 3), INTS(-5, -2, 10, -3, 7), 6));
}
