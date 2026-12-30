//// h
/*
 * A walk starts at the given cell to the east and goes around in a growing clockwise spiral, also outside the grid. Writes
 * the {row, column} of all rows * cols cells to out in the order in which they are visited.
 */
void spiral_matrix_iii(int rows, int cols, int r_start, int c_start, int (*out)[2]);
//// v1
/* Returns the place of a cell in the endless spiral from its offset to the start. */
static int number(int dr, int dc) {
    int k = imax(abs(dr), abs(dc));
    if (k == 0) return 0;
    int inner = (2 * k - 1) * (2 * k - 1);
    if (dc == k && dr > -k) return inner + dr + k - 1;
    if (dr == k) return inner + 2 * k - 1 + k - dc;
    if (dc == -k) return inner + 4 * k - 1 + k - dr;
    return inner + 6 * k - 1 + dc + k;
}

void spiral_matrix_iii(int rows, int cols, int r_start, int c_start, int (*out)[2]) {
    int n = rows * cols, (*cells)[2] = xmalloc((size_t)n * sizeof *cells); /* {place, r * cols + c} */
    for (int i = 0; i < n; i++) {
        cells[i][0] = number(i / cols - r_start, i % cols - c_start);
        cells[i][1] = i;
    }
    qsort(cells, (size_t)n, sizeof *cells, cmp_first);
    for (int i = 0; i < n; i++) {
        out[i][0] = cells[i][1] / cols;
        out[i][1] = cells[i][1] % cols;
    }
    free(cells);
}
//// v2
void spiral_matrix_iii(int rows, int cols, int r_start, int c_start, int (*out)[2]) {
    int r = r_start, c = c_start, dr = 0, dc = 1, found = 1;
    out[0][0] = r;
    out[0][1] = c;
    for (int side = 0; found < rows * cols; side++) {
        for (int step = 0; step < side / 2 + 1; step++) {
            r += dr;
            c += dc;
            if (r < 0 || r >= rows || c < 0 || c >= cols) continue;
            out[found][0] = r;
            out[found++][1] = c;
        }
        int old = dr;
        dr = dc;
        dc = -old;
    }
}
//// test
TEST(examples) {
    int a[4][2], b[1][2], c[9][2], d[30][2];
    spiral_matrix_iii(1, 4, 0, 0, a);
    CHECK_ARR(a[0], 8, 0, 0, 0, 1, 0, 2, 0, 3);
    spiral_matrix_iii(1, 1, 0, 0, b);
    CHECK_ARR(b[0], 2, 0, 0);
    spiral_matrix_iii(3, 3, 1, 1, c);
    CHECK_ARR(c[0], 18, 1, 1, 1, 2, 2, 2, 2, 1, 2, 0, 1, 0, 0, 0, 0, 1, 0, 2);
    spiral_matrix_iii(5, 6, 1, 4, d);
    CHECK_ARR(d[29], 2, 0, 0);
}
