//// h
/* Returns how much rain the bars hold between them. */
int trap(const int *height, int n);
//// v1
int trap(const int *height, int n) {
    int *left_max = xmalloc((size_t)n * sizeof *left_max);
    int *right_max = xmalloc((size_t)n * sizeof *right_max);
    for (int i = 0; i < n; i++) left_max[i] = imax(i > 0 ? left_max[i - 1] : 0, height[i]);
    for (int i = n - 1; i >= 0; i--) right_max[i] = imax(i < n - 1 ? right_max[i + 1] : 0, height[i]);
    int water = 0;
    for (int i = 0; i < n; i++) water += imin(left_max[i], right_max[i]) - height[i];
    free(left_max);
    free(right_max);
    return water;
}
//// v2
int trap(const int *height, int n) {
    int l = 0, r = n - 1, left_max = 0, right_max = 0, water = 0;
    while (l < r) {
        left_max = imax(left_max, height[l]);
        right_max = imax(right_max, height[r]);
        if (left_max < right_max) {
            water += left_max - height[l++];
        } else {
            water += right_max - height[r--];
        }
    }
    return water;
}
//// test
TEST(example1) {
    CHECK_INT(6, trap(INTS(0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1)));
}

TEST(example2) {
    CHECK_INT(9, trap(INTS(4, 2, 0, 3, 2, 5)));
}

TEST(no_walls) {
    CHECK_INT(0, trap(INTS(1, 2, 3)));
}
