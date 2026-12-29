//// h
/* Returns the number of pairs (row, column) that hold the same values in the same order. */
int equal_pairs(int n, int grid[n][n]);
//// v1
int equal_pairs(int n, int grid[n][n]) {
    int pairs = 0;
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            int i = 0;
            while (i < n && grid[r][i] == grid[i][c]) i++;
            if (i == n) pairs++;
        }
    }
    return pairs;
}
//// v2
/* Writes n values, `step` places apart, as text. The caller frees it. */
static char *key_of(const int *values, int n, int step) {
    StrBuf key = {0};
    for (int i = 0; i < n; i++) {
        sb_int(&key, values[i * step]);
        sb_char(&key, ',');
    }
    return sb_take(&key);
}

int equal_pairs(int n, int grid[n][n]) {
    StrMap rows = {0}; /* row -> how often it occurs */
    int pairs = 0;
    for (int r = 0; r < n; r++) {
        char *key = key_of(&grid[r][0], n, 1);
        ++*smap_at(&rows, key);
        free(key);
    }
    for (int c = 0; c < n; c++) {
        char *key = key_of(&grid[0][c], n, n);
        pairs += (int)smap_get(&rows, key, 0);
        free(key);
    }
    smap_free(&rows);
    return pairs;
}
//// sub
Turn each row into a `List<Integer>` and count it => Turn each row into a text and count it
//// test
TEST(examples) {
    int one[][3] = {{3, 2, 1}, {1, 7, 6}, {2, 7, 7}};
    CHECK_INT(1, equal_pairs(3, one));
    int two[][4] = {{3, 1, 2, 2}, {1, 4, 4, 5}, {2, 4, 2, 2}, {2, 4, 2, 2}};
    CHECK_INT(3, equal_pairs(4, two));
}
