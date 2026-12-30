//// h
/*
 * Returns the number of digits of the longest common prefix of a number of arr1 (m numbers) and one of arr2 (n numbers). All
 * numbers are positive.
 */
int longest_common_prefix(const int *arr1, int m, const int *arr2, int n);
//// v1
int longest_common_prefix(const int *arr1, int m, const int *arr2, int n) {
    HashMap prefixes = {0};
    for (int i = 0; i < m; i++) {
        for (int x = arr1[i]; x > 0; x /= 10) map_add(&prefixes, x);
    }
    int longest = 0, digits = 0;
    for (int i = 0; i < n; i++) {
        int y = arr2[i];
        while (y > longest && !map_has(&prefixes, y)) y /= 10;
        longest = imax(longest, y);
    }
    for (; longest > 0; longest /= 10) digits++;
    map_free(&prefixes);
    return digits;
}
//// v2
int longest_common_prefix(const int *arr1, int m, const int *arr2, int n) {
    int (*next)[10] = xcalloc(10 * (size_t)m + 1, sizeof *next), size = 1, best = 0; /* node 0 is the root, 0 no child */
    char digits[12];
    for (int i = 0; i < m; i++) {
        int at = 0;
        snprintf(digits, sizeof digits, "%d", arr1[i]);
        for (const char *c = digits; *c; c++) {
            int *child = &next[at][*c - '0'];
            if (*child == 0) *child = size++;
            at = *child;
        }
    }
    for (int i = 0; i < n; i++) {
        int depth = 0;
        snprintf(digits, sizeof digits, "%d", arr2[i]);
        for (int at = 0; digits[depth] && (at = next[at][digits[depth] - '0']) != 0;) depth++;
        best = imax(best, depth);
    }
    free(next);
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(3, longest_common_prefix(INTS(1, 10, 100), INTS(1000)));
    CHECK_INT(0, longest_common_prefix(INTS(1, 2, 3), INTS(4, 4, 4)));
    CHECK_INT(4, longest_common_prefix(INTS(5655359, 13), INTS(56554, 1)));
}
