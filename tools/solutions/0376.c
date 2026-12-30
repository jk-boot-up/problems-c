//// h
/* Returns the length of the longest subsequence that goes up and down in turn. */
int wiggle_max_length(const int *nums, int n);
//// v1
int wiggle_max_length(const int *nums, int n) {
    size_t size = (size_t)n * sizeof(int);
    int *up = xmalloc(size), *down = xmalloc(size), best = 1; /* longest one that ends at i with a step up or down */
    for (int i = 0; i < n; i++) {
        up[i] = down[i] = 1;
        for (int j = 0; j < i; j++) {
            if (nums[j] < nums[i]) up[i] = imax(up[i], down[j] + 1);
            if (nums[j] > nums[i]) down[i] = imax(down[i], up[j] + 1);
        }
        best = imax(best, imax(up[i], down[i]));
    }
    free(up);
    free(down);
    return best;
}
//// v2
int wiggle_max_length(const int *nums, int n) {
    int up = 1, down = 1;
    for (int i = 1; i < n; i++) {
        if (nums[i] > nums[i - 1]) up = down + 1;
        else if (nums[i] < nums[i - 1]) down = up + 1;
    }
    return imax(up, down);
}
//// test
TEST(examples) {
    CHECK_INT(6, wiggle_max_length(INTS(1, 7, 4, 9, 2, 5)));
    CHECK_INT(7, wiggle_max_length(INTS(1, 17, 5, 10, 13, 15, 10, 5, 16, 8)));
    CHECK_INT(2, wiggle_max_length(INTS(1, 2, 3, 4, 5, 6, 7, 8, 9)));
    CHECK_INT(1, wiggle_max_length(INTS(0, 0)));
    CHECK_INT(1, wiggle_max_length(INTS(5)));
    CHECK_INT(3, wiggle_max_length(INTS(3, 3, 3, 2, 5)));
}
