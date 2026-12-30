//// h
/*
 * In each row, soldiers (1) stand in front of civilians (0). Writes to out the indices of the k rows with the fewest
 * soldiers, the weakest first; for equal numbers, the smaller index comes first.
 */
void k_weakest_rows(int m, int n, int mat[m][n], int k, int *out);
//// v1
static int soldiers(const int *row, int n) {
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (row[mid] == 1) lo = mid + 1; else hi = mid;
    }
    return lo;
}

void k_weakest_rows(int m, int n, int mat[m][n], int k, int *out) {
    int *key = xmalloc((size_t)m * sizeof *key);
    for (int i = 0; i < m; i++) key[i] = soldiers(mat[i], n) * m + i;
    sort_ints(key, m);
    for (int i = 0; i < k; i++) out[i] = key[i] % m;
    free(key);
}
//// v2
void k_weakest_rows(int m, int n, int mat[m][n], int k, int *out) {
    int found = 0;
    for (int c = 0; c <= n; c++) {
        for (int r = 0; r < m && found < k; r++) {
            bool ends_here = (c == n || mat[r][c] == 0) && (c == 0 || mat[r][c - 1] == 1);
            if (ends_here) out[found++] = r;
        }
    }
}
//// test
TEST(examples) {
    int out[3];
    k_weakest_rows(GRID(5, {1, 1, 0, 0, 0}, {1, 1, 1, 1, 0}, {1, 0, 0, 0, 0}, {1, 1, 0, 0, 0}, {1, 1, 1, 1, 1}), 3, out);
    CHECK_ARR(out, 3, 2, 0, 3);
    k_weakest_rows(GRID(4, {1, 0, 0, 0}, {1, 1, 1, 1}, {1, 0, 0, 0}, {1, 0, 0, 0}), 2, out);
    CHECK_ARR(out, 2, 0, 2);
    k_weakest_rows(GRID(2, {1, 1}, {0, 0}), 2, out);
    CHECK_ARR(out, 2, 1, 0);
}
