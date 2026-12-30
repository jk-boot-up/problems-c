//// h
/*
 * Glasses form a pyramid with row + 1 glasses in each row; a full one overflows to equal parts into the two below it. Returns
 * how full (0 to 1) a glass is after pouring that many cups into the top glass.
 */
double champagne_tower(int poured, int query_row, int query_glass);
//// v1
/* Returns how much arrives at the glass; memo holds the known amounts, or -1. */
static double amount(double *memo, int poured, int row, int glass) {
    if (glass < 0 || glass > row) return 0;
    if (row == 0) return poured;
    double *known = &memo[row * (row + 1) / 2 + glass];
    if (*known < 0) {
        double left = amount(memo, poured, row - 1, glass - 1) - 1, right = amount(memo, poured, row - 1, glass) - 1;
        *known = (fmax(0, left) + fmax(0, right)) / 2;
    }
    return *known;
}

double champagne_tower(int poured, int query_row, int query_glass) {
    int glasses = (query_row + 1) * (query_row + 2) / 2;
    double *memo = xmalloc((size_t)glasses * sizeof *memo);
    for (int i = 0; i < glasses; i++) memo[i] = -1;
    double result = fmin(1, amount(memo, poured, query_row, query_glass));
    free(memo);
    return result;
}
//// v2
double champagne_tower(int poured, int query_row, int query_glass) {
    double *row = xcalloc((size_t)query_row + 2, sizeof *row);
    row[0] = poured;
    for (int r = 0; r < query_row; r++) {
        for (int g = r; g >= 0; g--) {
            double half = fmax(0, (row[g] - 1) / 2);
            row[g + 1] += half;
            row[g] = half;
        }
    }
    double result = fmin(1, row[query_glass]);
    free(row);
    return result;
}
//// test
TEST(examples) {
    CHECK_NEAR(0.0, champagne_tower(1, 1, 1));
    CHECK_NEAR(0.5, champagne_tower(2, 1, 1));
    CHECK_NEAR(1.0, champagne_tower(100000009, 33, 17));
    CHECK_NEAR(0.25, champagne_tower(4, 2, 0));
}
