//// h
/* arr holds different positive numbers in ascending order. Returns the k-th positive number that is missing. */
int find_kth_positive(const int *arr, int n, int k);
//// v1
int find_kth_positive(const int *arr, int n, int k) {
    for (int i = 0; i < n && arr[i] <= k; i++) k++; /* one more number is not missing */
    return k;
}
//// v2
int find_kth_positive(const int *arr, int n, int k) {
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2, missing = arr[mid] - mid - 1; /* numbers missing before arr[mid] */
        if (missing < k) lo = mid + 1; else hi = mid;
    }
    return lo + k;
}
//// test
TEST(examples) {
    CHECK_INT(9, find_kth_positive(INTS(2, 3, 4, 7, 11), 5));
    CHECK_INT(6, find_kth_positive(INTS(1, 2, 3, 4), 2));
    CHECK_INT(1, find_kth_positive(INTS(5), 1));
    CHECK_INT(6, find_kth_positive(INTS(5), 5));
}
