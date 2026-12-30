//// h
/*
 * A rhombus has its corners above, below, left and right of a center, all at the same distance (0 is a single cell); its sum
 * covers only the border. Returns the three largest different sums, or all if there are fewer, in descending order. The
 * caller frees them.
 */
Vec get_biggest_three(int m, int n, int grid[m][n]);
//// v1
/* Adds the sum to the up to three largest different ones. */
static void add(Vec *best, int sum) {
    int at = 0;
    while (at < best->len && best->data[at] > sum) at++;
    if (at == 3 || (at < best->len && best->data[at] == sum)) return;
    if (best->len < 3) vec_push(best, 0);
    for (int i = best->len - 1; i > at; i--) best->data[i] = best->data[i - 1];
    best->data[at] = sum;
}

Vec get_biggest_three(int m, int n, int grid[m][n]) {
    Vec best = {0};
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            for (int s = 0; s <= imin(imin(r, m - 1 - r), imin(c, n - 1 - c)); s++) {
                int sum = s == 0 ? grid[r][c] : 0;
                for (int i = 0; i < s; i++) {
                    sum += grid[r - s + i][c + i] + grid[r + i][c + s - i] + grid[r + s - i][c - i] + grid[r - i][c - s + i];
                }
                add(&best, sum);
            }
        }
    }
    return best;
}
//// v2
/* Adds the sum to the up to three largest different ones. */
static void add(Vec *best, int sum) {
    int at = 0;
    while (at < best->len && best->data[at] > sum) at++;
    if (at == 3 || (at < best->len && best->data[at] == sum)) return;
    if (best->len < 3) vec_push(best, 0);
    for (int i = best->len - 1; i > at; i--) best->data[i] = best->data[i - 1];
    best->data[at] = sum;
}

Vec get_biggest_three(int m, int n, int grid[m][n]) {
    int (*down)[n + 2] = xcalloc((size_t)m + 1, sizeof *down), (*up)[n + 2] = xcalloc((size_t)m + 1, sizeof *up);
    for (int r = 1; r <= m; r++) {
        for (int c = 1; c <= n; c++) {
            down[r][c] = down[r - 1][c - 1] + grid[r - 1][c - 1];
            up[r][c] = up[r - 1][c + 1] + grid[r - 1][c - 1];
        }
    }
    Vec best = {0};
    for (int r = 1; r <= m; r++) {
        for (int c = 1; c <= n; c++) {
            add(&best, grid[r - 1][c - 1]);
            for (int s = 1; s < imin(imin(r, m - r + 1), imin(c, n - c + 1)); s++) {
                int sum = down[r][c + s] - down[r - s][c]; /* top to right, without the top */
                sum += down[r + s][c] - down[r][c - s];    /* left to bottom, without the left */
                sum += up[r][c - s] - up[r - s][c];        /* top to left, without the top */
                sum += up[r + s][c] - up[r][c + s];        /* right to bottom, without the right */
                sum += grid[r - s - 1][c - 1] - grid[r + s - 1][c - 1];
                add(&best, sum);
            }
        }
    }
    free(down);
    free(up);
    return best;
}
//// sub
A sorted set keeps the three largest different sums. => A small sorted array keeps the three largest different sums.
//// test
TEST(examples) {
    CHECK_VEC("[228,216,211]", get_biggest_three(GRID(5, {3, 4, 5, 1, 3}, {3, 3, 4, 2, 3}, {20, 30, 200, 40, 10}, {1, 5, 5, 4, 1},
                                                      {4, 3, 2, 2, 5})));
    CHECK_VEC("[20,9,8]", get_biggest_three(GRID(3, {1, 2, 3}, {4, 5, 6}, {7, 8, 9})));
    CHECK_VEC("[7]", get_biggest_three(GRID(3, {7, 7, 7})));
}
