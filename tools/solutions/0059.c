//// h
/* Fills the matrix with 1 to n * n in a spiral that starts at the top left and goes to the right. */
void generate_matrix(int n, int matrix[n][n]);
//// v1
void generate_matrix(int n, int matrix[n][n]) {
    memset(matrix, 0, (size_t)n * sizeof *matrix); /* 0 = empty */
    int r = 0, c = 0, dr = 0, dc = 1;
    for (int value = 1; value <= n * n; value++) {
        matrix[r][c] = value;
        int a = r + dr, b = c + dc;
        if (a < 0 || b < 0 || a == n || b == n || matrix[a][b] != 0) { /* turn right */
            int t = dr;
            dr = dc;
            dc = -t;
        }
        r += dr;
        c += dc;
    }
}
//// v2
void generate_matrix(int n, int matrix[n][n]) {
    int top = 0, bottom = n - 1, left = 0, right = n - 1, value = 1;
    while (value <= n * n) {
        for (int c = left; c <= right; c++) matrix[top][c] = value++;
        top++;
        for (int r = top; r <= bottom; r++) matrix[r][right] = value++;
        right--;
        for (int c = right; c >= left; c--) matrix[bottom][c] = value++;
        bottom--;
        for (int r = bottom; r >= top; r--) matrix[r][left] = value++;
        left++;
    }
}
//// test
TEST(examples) {
    int three[3][3], one[1][1], four[4][4];
    generate_matrix(3, three);
    CHECK_GRID(three, 1, 2, 3, 8, 9, 4, 7, 6, 5);
    generate_matrix(1, one);
    CHECK_GRID(one, 1);
    generate_matrix(4, four);
    CHECK_GRID(four, 1, 2, 3, 4, 12, 13, 14, 5, 11, 16, 15, 6, 10, 9, 8, 7);
}
