//// h
/*
 * Returns the number of 3 x 3 parts that contain 1 to 9 once each with equal sums in all rows, columns and diagonals. All
 * numbers are from 0 to 15.
 */
int num_magic_squares_inside(int m, int n, int grid[m][n]);
//// v1
static bool is_magic(int m, int n, int grid[m][n], int r, int c) {
    int seen = 0, diagonal = 0, other = 0;
    for (int i = 0; i < 3; i++) {
        int row = 0, column = 0;
        for (int j = 0; j < 3; j++) {
            seen |= 1 << grid[r + i][c + j];
            row += grid[r + i][c + j];
            column += grid[r + j][c + i];
        }
        if (row != 15 || column != 15) return false;
        diagonal += grid[r + i][c + i];
        other += grid[r + i][c + 2 - i];
    }
    return seen == 0x3fe && diagonal == 15 && other == 15; /* the bits 1 to 9 */
}

int num_magic_squares_inside(int m, int n, int grid[m][n]) {
    int count = 0;
    for (int r = 0; r + 2 < m; r++) {
        for (int c = 0; c + 2 < n; c++) count += is_magic(m, n, grid, r, c);
    }
    return count;
}
//// v2
static const char CYCLE[] = "8167294381672943", BACKWARDS[] = "3492761834927618";
static const int RING[8][2] = {{0, 0}, {0, 1}, {0, 2}, {1, 2}, {2, 2}, {2, 1}, {2, 0}, {1, 0}};

int num_magic_squares_inside(int m, int n, int grid[m][n]) {
    int count = 0;
    for (int r = 0; r + 2 < m; r++) {
        for (int c = 0; c + 2 < n; c++) {
            if (grid[r + 1][c + 1] != 5 || grid[r][c] % 2 == 1) continue;
            char ring[9] = "";
            for (int i = 0; i < 8; i++) ring[i] = (char)('0' + grid[r + RING[i][0]][c + RING[i][1]]);
            count += strstr(CYCLE, ring) || strstr(BACKWARDS, ring);
        }
    }
    return count;
}
//// test
TEST(examples) {
    CHECK_INT(1, num_magic_squares_inside(GRID(4, {4, 3, 8, 4}, {9, 5, 1, 9}, {2, 7, 6, 2})));
    CHECK_INT(0, num_magic_squares_inside(GRID(1, {8})));
    CHECK_INT(0, num_magic_squares_inside(GRID(3, {5, 5, 5}, {5, 5, 5}, {5, 5, 5})));
    CHECK_INT(1, num_magic_squares_inside(GRID(3, {8, 1, 6}, {3, 5, 7}, {4, 9, 2})));
    CHECK_INT(0, num_magic_squares_inside(GRID(3, {1, 8, 3}, {6, 5, 4}, {7, 2, 9})));
    CHECK_INT(0, num_magic_squares_inside(GRID(3, {10, 3, 2}, {13, 5, 7}, {4, 9, 12})));
}
