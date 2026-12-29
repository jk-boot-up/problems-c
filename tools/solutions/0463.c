//// h
/* The cells with 1 form an island in the water (0). Returns the length of its coast. */
int island_perimeter(int m, int n, int grid[m][n]);
//// v1
static bool water(int m, int n, int grid[m][n], int r, int c) {
    return r < 0 || c < 0 || r == m || c == n || grid[r][c] == 0;
}

int island_perimeter(int m, int n, int grid[m][n]) {
    int perimeter = 0;
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            if (grid[r][c] == 0) continue;
            perimeter += water(m, n, grid, r - 1, c) + water(m, n, grid, r + 1, c);
            perimeter += water(m, n, grid, r, c - 1) + water(m, n, grid, r, c + 1);
        }
    }
    return perimeter;
}
//// v2
int island_perimeter(int m, int n, int grid[m][n]) {
    int land = 0, shared = 0;
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            if (grid[r][c] != 1) continue;
            land++;
            if (r > 0 && grid[r - 1][c] == 1) shared++;
            if (c > 0 && grid[r][c - 1] == 1) shared++;
        }
    }
    return 4 * land - 2 * shared;
}
//// test
TEST(examples) {
    CHECK_INT(16, island_perimeter(GRID(4, {0, 1, 0, 0}, {1, 1, 1, 0}, {0, 1, 0, 0}, {1, 1, 0, 0})));
    CHECK_INT(4, island_perimeter(GRID(1, {1})));
    CHECK_INT(4, island_perimeter(GRID(2, {1, 0})));
    CHECK_INT(8, island_perimeter(GRID(2, {1, 1}, {1, 1})));
}
