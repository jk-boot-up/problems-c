//// h
/* Moves every number k places on, row by row; the ones behind the end go to the beginning. Changes the grid itself. */
void shift_grid(int m, int n, int grid[m][n], int k);
//// v1
void shift_grid(int m, int n, int grid[m][n], int k) {
    for (; k > 0; k--) {
        int carried = grid[m - 1][n - 1];
        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) swap_int(&grid[r][c], &carried);
        }
    }
}
//// v2
void shift_grid(int m, int n, int grid[m][n], int k) {
    int total = m * n, *flat = xmalloc((size_t)total * sizeof *flat);
    for (int i = 0; i < total; i++) flat[(i + k) % total] = grid[i / n][i % n];
    memcpy(grid, flat, (size_t)total * sizeof *flat);
    free(flat);
}
//// test
TEST(examples) {
    int grid[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    shift_grid(3, 3, grid, 9);
    CHECK_GRID(grid, 1, 2, 3, 4, 5, 6, 7, 8, 9);
    shift_grid(3, 3, grid, 1);
    CHECK_GRID(grid, 9, 1, 2, 3, 4, 5, 6, 7, 8);
}
