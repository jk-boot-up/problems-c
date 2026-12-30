//// h
/* Returns the fewest letters to insert, delete or replace to turn word1 into word2. */
int min_distance(const char *word1, const char *word2);
//// v1
/* Distance between the first i letters of a and the first j letters of b. */
static int distance(const char *a, int i, const char *b, int j) {
    if (i == 0 || j == 0) return i + j;
    if (a[i - 1] == b[j - 1]) return distance(a, i - 1, b, j - 1);
    int delete = distance(a, i - 1, b, j), insert = distance(a, i, b, j - 1), replace = distance(a, i - 1, b, j - 1);
    return 1 + imin(replace, imin(delete, insert));
}

int min_distance(const char *word1, const char *word2) {
    return distance(word1, (int)strlen(word1), word2, (int)strlen(word2));
}
//// v2
int min_distance(const char *word1, const char *word2) {
    int m = (int)strlen(word1), n = (int)strlen(word2);
    int (*d)[n + 1] = xmalloc((size_t)(m + 1) * sizeof *d);
    for (int i = 0; i <= m; i++) d[i][0] = i;
    for (int j = 0; j <= n; j++) d[0][j] = j;
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (word1[i - 1] == word2[j - 1]) d[i][j] = d[i - 1][j - 1];
            else d[i][j] = 1 + imin(d[i - 1][j - 1], imin(d[i - 1][j], d[i][j - 1]));
        }
    }
    int result = d[m][n];
    free(d);
    return result;
}
//// test
TEST(distances) {
    CHECK_INT(3, min_distance("horse", "ros"));
    CHECK_INT(5, min_distance("intention", "execution"));
    CHECK_INT(3, min_distance("", "abc"));
    CHECK_INT(0, min_distance("abc", "abc"));
    CHECK_INT(3, min_distance("kitten", "sitting"));
}
