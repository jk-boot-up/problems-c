//// h
/* Returns the most water that two of the lines can hold between them. */
int max_area(const int *height, int n);
//// v1
int max_area(const int *height, int n) {
    int best = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            best = imax(best, imin(height[i], height[j]) * (j - i));
        }
    }
    return best;
}
//// v2
int max_area(const int *height, int n) {
    int l = 0, r = n - 1, best = 0;
    while (l < r) {
        best = imax(best, imin(height[l], height[r]) * (r - l));
        if (height[l] < height[r]) {
            l++;
        } else {
            r--;
        }
    }
    return best;
}
//// test
TEST(example1) {
    CHECK_INT(49, max_area(INTS(1, 8, 6, 2, 5, 4, 8, 3, 7)));
}

TEST(two_lines) {
    CHECK_INT(1, max_area(INTS(1, 1)));
}

TEST(decreasing) {
    CHECK_INT(16, max_area(INTS(4, 3, 2, 1, 4)));
}
