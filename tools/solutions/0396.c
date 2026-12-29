//// h
/* Returns the largest sum of i * a[i] over all rotations a of nums. */
int max_rotate_function(const int *nums, int n);
//// v1
int max_rotate_function(const int *nums, int n) {
    int best = INT_MIN;
    for (int k = 0; k < n; k++) {
        int f = 0;
        for (int i = 0; i < n; i++) f += i * nums[(i - k + n) % n];
        best = imax(best, f);
    }
    return best;
}
//// v2
int max_rotate_function(const int *nums, int n) {
    int sum = 0, f = 0;
    for (int i = 0; i < n; i++) {
        sum += nums[i];
        f += i * nums[i];
    }
    int best = f;
    for (int k = 1; k < n; k++) { /* all move up by one, the last one goes to the front */
        f += sum - n * nums[n - k];
        best = imax(best, f);
    }
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(26, max_rotate_function(INTS(4, 3, 2, 6)));
    CHECK_INT(0, max_rotate_function(INTS(100)));
    CHECK_INT(-1, max_rotate_function(INTS(-1, -2)));
    CHECK_INT(330, max_rotate_function(INTS(1, 2, 3, 4, 5, 6, 7, 8, 9, 10)));
}
