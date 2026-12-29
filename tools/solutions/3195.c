//// h
/* Returns the area of the smallest rectangle, parallel to the sides, that contains all ones; there is at least one. */
int minimum_area(int m, int n, int grid[m][n]);
//// v1
static bool is_empty(int m, int n, int grid[m][n], int top, int bottom, int left, int right) {
    for (int r = top; r <= bottom; r++) {
        for (int c = left; c <= right; c++) {
            if (grid[r][c] == 1) return false;
        }
    }
    return true;
}

int minimum_area(int m, int n, int grid[m][n]) {
    int top = 0, bottom = m - 1, left = 0, right = n - 1;
    while (is_empty(m, n, grid, top, top, left, right)) top++;
    while (is_empty(m, n, grid, bottom, bottom, left, right)) bottom--;
    while (is_empty(m, n, grid, top, bottom, left, left)) left++;
    while (is_empty(m, n, grid, top, bottom, right, right)) right--;
    return (bottom - top + 1) * (right - left + 1);
}
//// v2
int minimum_area(int m, int n, int grid[m][n]) {
    int top = m, bottom = -1, left = n, right = -1;
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            if (grid[r][c] == 0) continue;
            top = imin(top, r);
            bottom = r;
            left = imin(left, c);
            right = imax(right, c);
        }
    }
    return (bottom - top + 1) * (right - left + 1);
}
//// test
TEST(examples) {
    CHECK_INT(6, minimum_area(GRID(3, {0, 1, 0}, {1, 0, 1})));
    CHECK_INT(1, minimum_area(GRID(2, {1, 0}, {0, 0})));
    CHECK_INT(4, minimum_area(GRID(4, {0, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 0})));
}
