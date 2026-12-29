//// h
/* Writes the matrix with rows and columns exchanged to out. */
void transpose(int m, int n, int matrix[m][n], int out[n][m]);
//// v1
enum { BLOCK = 32 };

void transpose(int m, int n, int matrix[m][n], int out[n][m]) {
    for (int top = 0; top < m; top += BLOCK) {
        for (int left = 0; left < n; left += BLOCK) {
            for (int r = top; r < imin(m, top + BLOCK); r++) {
                for (int c = left; c < imin(n, left + BLOCK); c++) out[c][r] = matrix[r][c];
            }
        }
    }
}
//// v2
void transpose(int m, int n, int matrix[m][n], int out[n][m]) {
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) out[c][r] = matrix[r][c];
    }
}
//// test
TEST(examples) {
    int a[3][3], b[3][2], c[1][1];
    transpose(GRID(3, {1, 2, 3}, {4, 5, 6}, {7, 8, 9}), a);
    CHECK_GRID(a, 1, 4, 7, 2, 5, 8, 3, 6, 9);
    transpose(GRID(3, {1, 2, 3}, {4, 5, 6}), b);
    CHECK_GRID(b, 1, 4, 2, 5, 3, 6);
    transpose(GRID(1, {7}), c);
    CHECK_GRID(c, 7);
}

TEST(larger_than_a_block) {
    int matrix[40][70], out[70][40];
    for (int i = 0; i < 40 * 70; i++) matrix[i / 70][i % 70] = i;
    transpose(40, 70, matrix, out);
    for (int i = 0; i < 40 * 70; i++) CHECK_INT(i, out[i % 70][i / 70]);
}
