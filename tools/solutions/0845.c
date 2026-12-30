//// h
/* A mountain first rises and then falls, both strictly. Returns the length of the longest contiguous one, or 0. */
int longest_mountain(const int *arr, int n);
//// v1
int longest_mountain(const int *arr, int n) {
    int *up = xcalloc((size_t)n, sizeof *up), *down = xcalloc((size_t)n, sizeof *down), best = 0;
    for (int i = 1; i < n; i++) {
        if (arr[i - 1] < arr[i]) up[i] = up[i - 1] + 1;
    }
    for (int i = n - 2; i >= 0; i--) {
        if (arr[i] > arr[i + 1]) down[i] = down[i + 1] + 1;
    }
    for (int i = 0; i < n; i++) {
        if (up[i] > 0 && down[i] > 0) best = imax(best, up[i] + down[i] + 1);
    }
    free(up);
    free(down);
    return best;
}
//// v2
int longest_mountain(const int *arr, int n) {
    int best = 0, foot = 0;
    while (foot + 1 < n) {
        int peak = foot;
        while (peak + 1 < n && arr[peak] < arr[peak + 1]) peak++;
        int end = peak;
        while (end + 1 < n && arr[end] > arr[end + 1]) end++;
        if (peak > foot && end > peak) best = imax(best, end - foot + 1);
        foot = imax(end, foot + 1);
    }
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(5, longest_mountain(INTS(2, 1, 4, 7, 3, 2, 5)));
    CHECK_INT(0, longest_mountain(INTS(2, 2, 2)));
    CHECK_INT(0, longest_mountain(INTS(1, 2, 3)));
    CHECK_INT(3, longest_mountain(INTS(0, 1, 0, 1, 0)));
}
