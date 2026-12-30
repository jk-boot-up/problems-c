//// h
/*
 * Returns in how many ways an m x n grid (m <= 5) can be painted with three colors so that neighbours differ, modulo
 * 1,000,000,007.
 */
int color_the_grid(int m, int n);
//// v1
#define MOD 1000000007

int color_the_grid(int m, int n) {
    int size = 1;
    for (int i = 0; i < m; i++) size *= 3;
    long long *ways = xcalloc((size_t)size, sizeof *ways); /* index: the last m colors in base 3, the newest digit last */
    long long *next = xmalloc((size_t)size * sizeof *next), total = 0;
    ways[0] = 1;
    for (int cell = 0; cell < m * n; cell++) {
        memset(next, 0, (size_t)size * sizeof *next);
        for (int p = 0; p < size; p++) {
            int above = p % 3, left = p / (size / 3);
            for (int color = 0; color < 3; color++) {
                if ((cell % m > 0 && color == above) || (cell >= m && color == left)) continue;
                int q = p % (size / 3) * 3 + color;
                next[q] = (next[q] + ways[p]) % MOD;
            }
        }
        long long *t = ways;
        ways = next;
        next = t;
    }
    for (int p = 0; p < size; p++) total += ways[p];
    free(ways);
    free(next);
    return (int)(total % MOD);
}
//// v2
#define MOD 1000000007

enum { ROWS_MAX = 5, COLUMNS_MAX = 48 }; /* 3 * 2 * 2 * 2 * 2 columns without equal neighbours */

/* Adds all columns that start with the first r colors of column. */
static void build(int m, int r, int column[ROWS_MAX], int (*columns)[ROWS_MAX], int *count) {
    if (r == m) {
        memcpy(columns[(*count)++], column, sizeof *columns);
        return;
    }
    for (int color = 0; color < 3; color++) {
        if (r > 0 && column[r - 1] == color) continue;
        column[r] = color;
        build(m, r + 1, column, columns, count);
    }
}

int color_the_grid(int m, int n) {
    int columns[COLUMNS_MAX][ROWS_MAX], column[ROWS_MAX] = {0}, count = 0;
    bool fits[COLUMNS_MAX][COLUMNS_MAX];
    long long ways[COLUMNS_MAX], next[COLUMNS_MAX], total = 0; /* ways per last column */
    build(m, 0, column, columns, &count);
    for (int a = 0; a < count; a++) {
        ways[a] = 1;
        for (int b = 0; b < count; b++) {
            fits[a][b] = true;
            for (int r = 0; r < m; r++) fits[a][b] &= columns[a][r] != columns[b][r];
        }
    }
    for (int c = 1; c < n; c++) {
        for (int a = 0; a < count; a++) {
            next[a] = 0;
            for (int b = 0; b < count; b++) next[a] += fits[a][b] ? ways[b] : 0;
            next[a] %= MOD;
        }
        memcpy(ways, next, (size_t)count * sizeof *ways);
    }
    for (int a = 0; a < count; a++) total += ways[a];
    return (int)(total % MOD);
}
//// test
TEST(examples) {
    CHECK_INT(3, color_the_grid(1, 1));
    CHECK_INT(6, color_the_grid(1, 2));
    CHECK_INT(580986, color_the_grid(5, 5));
    CHECK_INT(18, color_the_grid(2, 2));
    CHECK_INT(246, color_the_grid(3, 3));
}
