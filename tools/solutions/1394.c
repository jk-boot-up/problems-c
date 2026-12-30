//// h
/* Returns the largest number (all are >= 1) that occurs exactly as often as its value says, or -1. */
int find_lucky(const int *arr, int n);
//// v1
int find_lucky(const int *arr, int n) {
    int *sorted = copy_ints(arr, n), lucky = -1;
    sort_ints(sorted, n);
    for (int end = n - 1, start; end >= 0 && lucky < 0; end = start) {
        for (start = end; start >= 0 && sorted[start] == sorted[end];) start--;
        if (end - start == sorted[end]) lucky = sorted[end];
    }
    free(sorted);
    return lucky;
}
//// v2
int find_lucky(const int *arr, int n) {
    int *count = xcalloc((size_t)n + 1, sizeof *count), lucky = n;
    for (int i = 0; i < n; i++) {
        if (arr[i] <= n) count[arr[i]]++; /* larger numbers cannot be lucky */
    }
    while (lucky > 0 && count[lucky] != lucky) lucky--;
    free(count);
    return lucky > 0 ? lucky : -1;
}
//// test
TEST(examples) {
    CHECK_INT(2, find_lucky(INTS(2, 2, 3, 4)));
    CHECK_INT(3, find_lucky(INTS(1, 2, 2, 3, 3, 3)));
    CHECK_INT(-1, find_lucky(INTS(2, 2, 2, 3, 3)));
    CHECK_INT(-1, find_lucky(INTS(500)));
}
