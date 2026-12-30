//// h
/*
 * The columns of the matrix of zeros and ones can be put in any order. Returns the largest possible area of a rectangle that
 * holds only ones.
 */
int largest_submatrix(int m, int n, int matrix[m][n]);
//// v1
int largest_submatrix(int m, int n, int matrix[m][n]) {
    int *height = xcalloc((size_t)n, sizeof *height), best = 0;
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) height[c] = matrix[r][c] == 0 ? 0 : height[c] + 1;
        int *sorted = copy_ints(height, n);
        sort_ints(sorted, n);
        for (int i = 0; i < n; i++) best = imax(best, sorted[i] * (n - i));
        free(sorted);
    }
    free(height);
    return best;
}
//// v2
typedef struct {
    int column, height;
} Run;

int largest_submatrix(int m, int n, int matrix[m][n]) {
    Run *runs = xmalloc((size_t)n * sizeof *runs); /* the columns with ones up to this row, the highest first */
    bool *kept = xmalloc((size_t)n * sizeof *kept);
    int size = 0, best = 0;
    for (int r = 0; r < m; r++) {
        int count = 0;
        memset(kept, 0, (size_t)n * sizeof *kept);
        for (int i = 0; i < size; i++) {
            if (matrix[r][runs[i].column] == 0) continue;
            kept[runs[i].column] = true;
            runs[count++] = (Run){runs[i].column, runs[i].height + 1};
        }
        for (int c = 0; c < n; c++) {
            if (matrix[r][c] == 1 && !kept[c]) runs[count++] = (Run){c, 1};
        }
        size = count;
        for (int i = 0; i < size; i++) best = imax(best, (i + 1) * runs[i].height);
    }
    free(runs);
    free(kept);
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(4, largest_submatrix(GRID(3, {0, 0, 1}, {1, 1, 1}, {1, 0, 1})));
    CHECK_INT(3, largest_submatrix(GRID(5, {1, 0, 1, 0, 1})));
    CHECK_INT(2, largest_submatrix(GRID(3, {1, 1, 0}, {1, 0, 1})));
    CHECK_INT(0, largest_submatrix(GRID(1, {0})));
}
