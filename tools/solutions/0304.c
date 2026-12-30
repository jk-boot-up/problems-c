//// h
/* A matrix that never changes and answers questions for sums. Release it with num_matrix_free. */
typedef struct NumMatrix NumMatrix;

/* Works with a copy of the matrix. */
NumMatrix *num_matrix_create(int m, int n, int matrix[m][n]);
/* Returns the sum of the rectangle with the corners (row1, col1) and (row2, col2). */
int num_matrix_sum_region(const NumMatrix *a, int row1, int col1, int row2, int col2);
void num_matrix_free(NumMatrix *a);
//// v1
struct NumMatrix {
    int n;
    int *cells; /* row by row */
};

NumMatrix *num_matrix_create(int m, int n, int matrix[m][n]) {
    NumMatrix *a = xmalloc(sizeof *a);
    *a = (NumMatrix){n, copy_ints(&matrix[0][0], m * n)};
    return a;
}

int num_matrix_sum_region(const NumMatrix *a, int row1, int col1, int row2, int col2) {
    int sum = 0;
    for (int r = row1; r <= row2; r++) {
        for (int c = col1; c <= col2; c++) sum += a->cells[r * a->n + c];
    }
    return sum;
}

void num_matrix_free(NumMatrix *a) {
    free(a->cells);
    free(a);
}
//// v2
struct NumMatrix {
    int width;
    int *sums; /* sums[r * width + c] = sum of the first c numbers in row r */
};

NumMatrix *num_matrix_create(int m, int n, int matrix[m][n]) {
    NumMatrix *a = xmalloc(sizeof *a);
    *a = (NumMatrix){n + 1, xcalloc((size_t)(m * (n + 1)), sizeof(int))};
    for (int r = 0; r < m; r++) {
        int *row = a->sums + r * a->width;
        for (int c = 0; c < n; c++) row[c + 1] = row[c] + matrix[r][c];
    }
    return a;
}

int num_matrix_sum_region(const NumMatrix *a, int row1, int col1, int row2, int col2) {
    int sum = 0;
    for (int r = row1; r <= row2; r++) sum += a->sums[r * a->width + col2 + 1] - a->sums[r * a->width + col1];
    return sum;
}

void num_matrix_free(NumMatrix *a) {
    free(a->sums);
    free(a);
}
//// v3
struct NumMatrix {
    int width;
    int *prefix; /* prefix[r * width + c] = sum of the first c numbers in the first r rows */
};

NumMatrix *num_matrix_create(int m, int n, int matrix[m][n]) {
    NumMatrix *a = xmalloc(sizeof *a);
    *a = (NumMatrix){n + 1, xcalloc((size_t)((m + 1) * (n + 1)), sizeof(int))};
    for (int r = 1; r <= m; r++) {
        int *row = a->prefix + r * a->width, *above = row - a->width;
        for (int c = 1; c <= n; c++) row[c] = matrix[r - 1][c - 1] + above[c] + row[c - 1] - above[c - 1];
    }
    return a;
}

int num_matrix_sum_region(const NumMatrix *a, int row1, int col1, int row2, int col2) {
    const int *above = a->prefix + row1 * a->width, *last = a->prefix + (row2 + 1) * a->width;
    return last[col2 + 1] - above[col2 + 1] - last[col1] + above[col1];
}

void num_matrix_free(NumMatrix *a) {
    free(a->prefix);
    free(a);
}
//// test
TEST(example) {
    int matrix[5][5] = {{3, 0, 1, 4, 2}, {5, 6, 3, 2, 1}, {1, 2, 0, 1, 5}, {4, 1, 0, 1, 7}, {1, 0, 3, 0, 5}};
    NumMatrix *a = num_matrix_create(5, 5, matrix);
    CHECK_INT(8, num_matrix_sum_region(a, 2, 1, 4, 3));
    CHECK_INT(11, num_matrix_sum_region(a, 1, 1, 2, 2));
    CHECK_INT(12, num_matrix_sum_region(a, 1, 2, 2, 4));
    CHECK_INT(3, num_matrix_sum_region(a, 0, 0, 0, 0));
    CHECK_INT(58, num_matrix_sum_region(a, 0, 0, 4, 4));
    num_matrix_free(a);
}
