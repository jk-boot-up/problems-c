//// h
/* Sorts each diagonal of the matrix (numbers from 1 to 100) from the upper left to the lower right, in place. */
void diagonal_sort(int m, int n, int mat[m][n]);
//// v1
void diagonal_sort(int m, int n, int mat[m][n]) {
    Heap *heaps = xcalloc((size_t)(m + n), sizeof *heaps); /* one per diagonal, by row - column + n */
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) heap_push(&heaps[r - c + n], mat[r][c], 0, 0);
    }
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) mat[r][c] = (int)heap_pop(&heaps[r - c + n]).key;
    }
    for (int d = 0; d < m + n; d++) heap_free(&heaps[d]);
    free(heaps);
}
//// v2
/* Sorts the diagonal that begins in this cell. */
static void sort(int m, int n, int mat[m][n], int row, int col) {
    int count[101] = {0}, length = imin(m - row, n - col);
    for (int i = 0; i < length; i++) count[mat[row + i][col + i]]++;
    for (int i = 0, value = 0; i < length; i++) {
        while (count[value] == 0) value++;
        count[value]--;
        mat[row + i][col + i] = value;
    }
}

void diagonal_sort(int m, int n, int mat[m][n]) {
    for (int c = 0; c < n; c++) sort(m, n, mat, 0, c);
    for (int r = 1; r < m; r++) sort(m, n, mat, r, 0);
}
//// test
TEST(examples) {
    int a[][4] = {{3, 3, 1, 1}, {2, 2, 1, 2}, {1, 1, 1, 2}}, c[][1] = {{7}};
    int b[][6] = {{11, 25, 66, 1, 69, 7}, {23, 55, 17, 45, 15, 52}, {75, 31, 36, 44, 58, 8},
                  {22, 27, 33, 25, 68, 4}, {84, 28, 14, 11, 5, 50}};
    diagonal_sort(3, 4, a);
    CHECK_GRID(a, 1, 1, 1, 1, 1, 2, 2, 2, 1, 2, 3, 3);
    diagonal_sort(5, 6, b);
    CHECK_GRID(b, 5, 17, 4, 1, 52, 7, 11, 11, 25, 45, 8, 69, 14, 23, 25, 44, 58, 15, 22, 27, 31, 36, 50, 66, 84, 28, 75, 33, 55,
               68);
    diagonal_sort(1, 1, c);
    CHECK_GRID(c, 7);
}
