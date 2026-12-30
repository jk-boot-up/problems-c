//// h
/* Returns a shortest string that has both strings as subsequences. The caller frees it. */
char *shortest_common_supersequence(const char *str1, const char *str2);
//// v1
/* Returns a copy of the text with one more character. */
static char *extended(const char *text, char c) {
    size_t length = strlen(text);
    char *out = xmalloc(length + 2);
    memcpy(out, text, length);
    out[length] = c;
    out[length + 1] = '\0';
    return out;
}

char *shortest_common_supersequence(const char *str1, const char *str2) {
    int m = (int)strlen(str2);
    char **row = xmalloc(((size_t)m + 1) * sizeof *row); /* the results for a prefix of str1 and each prefix of str2 */
    for (int j = 0; j <= m; j++) row[j] = copy_mem(str2, j);
    for (int i = 1; str1[i - 1]; i++) {
        char *diagonal = row[0], a = str1[i - 1];
        row[0] = copy_mem(str1, i);
        for (int j = 1; j <= m; j++) {
            char *above = row[j], b = str2[j - 1];
            if (a == b) row[j] = extended(diagonal, a);
            else row[j] = strlen(above) <= strlen(row[j - 1]) ? extended(above, a) : extended(row[j - 1], b);
            free(diagonal);
            diagonal = above;
        }
        free(diagonal);
    }
    char *result = row[m];
    for (int j = 0; j < m; j++) free(row[j]);
    free(row);
    return result;
}
//// v2
char *shortest_common_supersequence(const char *str1, const char *str2) {
    int m = (int)strlen(str1), n = (int)strlen(str2);
    int (*lcs)[n + 1] = xcalloc((size_t)m + 1, sizeof *lcs); /* longest common subsequence of each pair of prefixes */
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            lcs[i][j] = str1[i - 1] == str2[j - 1] ? lcs[i - 1][j - 1] + 1 : imax(lcs[i - 1][j], lcs[i][j - 1]);
        }
    }
    int at = m + n - lcs[m][n]; /* the result is written from the end */
    char *out = xmalloc((size_t)at + 1);
    out[at] = '\0';
    for (int i = m, j = n; at > 0;) {
        if (i > 0 && j > 0 && str1[i - 1] == str2[j - 1]) {
            out[--at] = str1[--i];
            j--;
        } else if (j == 0 || (i > 0 && lcs[i - 1][j] >= lcs[i][j - 1])) {
            out[--at] = str1[--i];
        } else {
            out[--at] = str2[--j];
        }
    }
    free(lcs);
    return out;
}
//// sub
**O(m · (n + m))** — two rows of strings. => **O(m · (n + m))** — one row of strings.
//// test
static bool contains(const char *s, const char *part) {
    for (; *s && *part; s++) part += *s == *part;
    return !*part;
}

static void check(int length, const char *a, const char *b) {
    char *s = shortest_common_supersequence(a, b);
    CHECK_INT(length, (int)strlen(s));
    CHECK(contains(s, a));
    CHECK(contains(s, b));
    free(s);
}

TEST(examples) {
    check(5, "abac", "cab");
    check(8, "aaaaaaaa", "aaaaaaaa");
    check(6, "abc", "xyz");
    check(7, "banana", "ananas");
}
