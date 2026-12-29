//// h
/* The numbers never rise from left to right or from top to bottom. Returns how many are negative. */
int count_negatives(int m, int n, int grid[m][n]);
//// v1
int count_negatives(int m, int n, int grid[m][n]) {
    int count = 0;
    for (int r = 0; r < m; r++) {
        int lo = 0, hi = n; /* search the first negative number */
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (grid[r][mid] < 0) hi = mid; else lo = mid + 1;
        }
        count += n - lo;
    }
    return count;
}
//// v2
int count_negatives(int m, int n, int grid[m][n]) {
    int r = m - 1, c = 0, count = 0;
    while (r >= 0 && c < n) {
        if (grid[r][c] < 0) {
            count += n - c;
            r--;
        } else {
            c++;
        }
    }
    return count;
}
//// test
TEST(examples) {
    CHECK_INT(8, count_negatives(GRID(4, {4, 3, 2, -1}, {3, 2, 1, -1}, {1, 1, -1, -2}, {-1, -1, -2, -3})));
    CHECK_INT(0, count_negatives(GRID(2, {3, 2}, {1, 0})));
    CHECK_INT(1, count_negatives(GRID(1, {-1})));
    CHECK_INT(3, count_negatives(GRID(3, {5, 1, 0}, {-5, -5, -5})));
}
