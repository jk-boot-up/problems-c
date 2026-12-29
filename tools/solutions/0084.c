//// h
/* Returns the area of the largest rectangle inside bars of width 1. */
int largest_rectangle_area(const int *heights, int n);
//// v1
int largest_rectangle_area(const int *heights, int n) {
    int best = 0;
    for (int left = 0; left < n; left++) {
        int lowest = heights[left];
        for (int right = left; right < n; right++) {
            lowest = imin(lowest, heights[right]);
            best = imax(best, lowest * (right - left + 1));
        }
    }
    return best;
}
//// v2
int largest_rectangle_area(const int *heights, int n) {
    Vec stack = {0}; /* indices of bars, heights never falling */
    int best = 0;
    for (int i = 0; i <= n; i++) {
        int h = i == n ? 0 : heights[i];
        while (stack.len > 0 && heights[vec_top(&stack)] > h) {
            int height = heights[vec_pop(&stack)];
            int left = stack.len == 0 ? -1 : vec_top(&stack);
            best = imax(best, height * (i - left - 1));
        }
        vec_push(&stack, i);
    }
    vec_free(&stack);
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(10, largest_rectangle_area(INTS(2, 1, 5, 6, 2, 3)));
    CHECK_INT(4, largest_rectangle_area(INTS(2, 4)));
}

TEST(flat) {
    CHECK_INT(9, largest_rectangle_area(INTS(3, 3, 3)));
}
