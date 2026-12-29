//// h
/* The n >= 3 numbers rise up to one peak and fall behind it. Returns the index of the peak. */
int peak_index_in_mountain_array(const int *arr, int n);
//// v1
int peak_index_in_mountain_array(const int *arr, int n) {
    int i = 0;
    while (i + 1 < n && arr[i] < arr[i + 1]) i++;
    return i;
}
//// v2
int peak_index_in_mountain_array(const int *arr, int n) {
    int lo = 0, hi = n - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (arr[mid] < arr[mid + 1]) lo = mid + 1; else hi = mid;
    }
    return lo;
}
//// test
TEST(examples) {
    CHECK_INT(1, peak_index_in_mountain_array(INTS(0, 1, 0)));
    CHECK_INT(1, peak_index_in_mountain_array(INTS(0, 2, 1, 0)));
    CHECK_INT(4, peak_index_in_mountain_array(INTS(1, 3, 5, 7, 9, 4, 2)));
}
