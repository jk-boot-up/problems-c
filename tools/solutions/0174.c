//// h
/*
 * Each room changes the health of a knight by its number (-1,000 to 1,000); at 0 the knight dies. Ways go only right and
 * down. Returns the smallest health at the start with which the knight gets from the top left to the bottom right room.
 */
int calculate_minimum_hp(int m, int n, int dungeon[m][n]);
//// v1
static bool survives(int m, int n, int dungeon[m][n], int start) {
    int *health = xcalloc((size_t)n, sizeof *health); /* most health in each room of a row; 0 = no way */
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            int before = r == 0 && c == 0 ? start : imax(health[c], c > 0 ? health[c - 1] : 0);
            health[c] = before > 0 ? imax(0, before + dungeon[r][c]) : 0;
        }
    }
    bool result = health[n - 1] > 0;
    free(health);
    return result;
}

int calculate_minimum_hp(int m, int n, int dungeon[m][n]) {
    int lo = 1, hi = 1000 * (m + n) + 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (survives(m, n, dungeon, mid)) hi = mid; else lo = mid + 1;
    }
    return lo;
}
//// v2
int calculate_minimum_hp(int m, int n, int dungeon[m][n]) {
    int *need = xmalloc((size_t)(n + 1) * sizeof *need); /* health needed before each room of a row */
    for (int c = 0; c <= n; c++) need[c] = INT_MAX / 2;
    need[n - 1] = 1; /* after the last room */
    for (int r = m - 1; r >= 0; r--) {
        for (int c = n - 1; c >= 0; c--) need[c] = imax(1, imin(need[c], need[c + 1]) - dungeon[r][c]);
    }
    int result = need[0];
    free(need);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(7, calculate_minimum_hp(GRID(3, {-2, -3, 3}, {-5, -10, 1}, {10, 30, -5})));
    CHECK_INT(1, calculate_minimum_hp(GRID(1, {0})));
    CHECK_INT(1, calculate_minimum_hp(GRID(1, {100})));
    CHECK_INT(4, calculate_minimum_hp(GRID(2, {-1, -2})));
}
