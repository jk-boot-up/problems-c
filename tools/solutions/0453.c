//// h
/* A move adds 1 to all numbers except one. Returns the fewest moves until all are equal. */
int min_moves(const int *nums, int n);
//// v1
int min_moves(const int *nums, int n) {
    int *a = copy_ints(nums, n), moves = 0;
    while (true) {
        int max = 0;
        bool equal = true;
        for (int i = 1; i < n; i++) {
            equal &= a[i] == a[0];
            if (a[i] > a[max]) max = i;
        }
        if (equal) break;
        for (int i = 0; i < n; i++) a[i] += i != max;
        moves++;
    }
    free(a);
    return moves;
}
//// v2
int min_moves(const int *nums, int n) {
    int *a = copy_ints(nums, n), moves = 0;
    sort_ints(a, n);
    for (int i = n - 1; i > 0; i--) moves += a[i] - a[0];
    free(a);
    return moves;
}
//// v3
int min_moves(const int *nums, int n) {
    long long sum = 0;
    int min = INT_MAX;
    for (int i = 0; i < n; i++) {
        sum += nums[i];
        min = imin(min, nums[i]);
    }
    return (int)(sum - (long long)min * n);
}
//// test
TEST(examples) {
    CHECK_INT(3, min_moves(INTS(1, 2, 3)));
    CHECK_INT(0, min_moves(INTS(1, 1, 1)));
    CHECK_INT(5, min_moves(INTS(-2, 3)));
    CHECK_INT(7, min_moves(INTS(1, 2, 5, 3)));
}
