//// h
/*
 * The Y on a grid with an odd side n consists of both diagonals down to the center and the line below it. Returns the fewest
 * cells (0, 1 or 2) to change so that the Y has one value and all other cells have another one.
 */
int minimum_operations_to_write_y(int n, int grid[n][n]);
//// v1
int minimum_operations_to_write_y(int n, int grid[n][n]) {
    int best = n * n;
    for (int a = 0; a < 3; a++) {
        for (int b = 0; b < 3; b++) {
            if (a == b) continue;
            int changes = 0;
            for (int r = 0; r < n; r++) {
                for (int c = 0; c < n; c++) {
                    bool y = r > n / 2 ? c == n / 2 : c == r || c + r == n - 1;
                    changes += grid[r][c] != (y ? a : b);
                }
            }
            best = imin(best, changes);
        }
    }
    return best;
}
//// v2
int minimum_operations_to_write_y(int n, int grid[n][n]) {
    int inside[3] = {0}, outside[3] = {0}, keep = 0;
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            bool y = r > n / 2 ? c == n / 2 : c == r || c + r == n - 1;
            (y ? inside : outside)[grid[r][c]]++;
        }
    }
    for (int a = 0; a < 3; a++) {
        for (int b = 0; b < 3; b++) {
            if (a != b) keep = imax(keep, inside[a] + outside[b]);
        }
    }
    return n * n - keep;
}
//// test
TEST(examples) {
    int a[][3] = {{1, 2, 2}, {1, 1, 0}, {0, 1, 0}}, b[][3] = {{1, 1, 1}, {1, 1, 1}, {1, 1, 1}};
    int c[][5] = {{0, 1, 0, 1, 0}, {2, 1, 0, 1, 2}, {2, 2, 2, 0, 1}, {2, 2, 2, 2, 2}, {2, 1, 2, 2, 2}};
    CHECK_INT(3, minimum_operations_to_write_y(3, a));
    CHECK_INT(12, minimum_operations_to_write_y(5, c));
    CHECK_INT(4, minimum_operations_to_write_y(3, b));
}
