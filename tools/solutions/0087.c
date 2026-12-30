//// h
/*
 * To scramble a text, cut it into two parts, swap them or not, and do the same with each part. Returns whether s2, which is
 * as long as s1, can be a scrambled s1. Both have only letters from a to z.
 */
bool is_scramble(const char *s1, const char *s2);
//// v1
typedef struct {
    const char *s1, *s2;
    int n;
    signed char *memo; /* for each start in s1, start in s2 and length: 1 = yes, -1 = no, 0 = not known yet */
} State;

static bool same_letters(const char *a, const char *b, int length) {
    int count[26] = {0};
    for (int i = 0; i < length; i++) {
        count[a[i] - 'a']++;
        count[b[i] - 'a']--;
    }
    for (int c = 0; c < 26; c++) {
        if (count[c] != 0) return false;
    }
    return true;
}

/* Compares the parts of this length that start at i and at j. */
static bool check(const State *t, int i, int j, int length) {
    if (strncmp(t->s1 + i, t->s2 + j, (size_t)length) == 0) return true;
    signed char *known = &t->memo[(i * t->n + j) * (t->n + 1) + length];
    if (*known != 0) return *known > 0;
    bool result = false;
    if (same_letters(t->s1 + i, t->s2 + j, length)) {
        for (int k = 1; k < length && !result; k++) {
            result = (check(t, i, j, k) && check(t, i + k, j + k, length - k)) ||
                     (check(t, i, j + length - k, k) && check(t, i + k, j, length - k));
        }
    }
    *known = result ? 1 : -1;
    return result;
}

bool is_scramble(const char *s1, const char *s2) {
    int n = (int)strlen(s1);
    State state = {s1, s2, n, xcalloc((size_t)(n * n * (n + 1)), 1)};
    bool result = check(&state, 0, 0, n);
    free(state.memo);
    return result;
}
//// v2
bool is_scramble(const char *s1, const char *s2) {
    int n = (int)strlen(s1);
    bool (*ok)[n][n] = xcalloc((size_t)(n + 1), sizeof *ok); /* ok[length][start in s1][start in s2] */
    for (int length = 1; length <= n; length++) {
        for (int i = 0; i + length <= n; i++) {
            for (int j = 0; j + length <= n; j++) {
                bool fits = length == 1 && s1[i] == s2[j];
                for (int k = 1; k < length && !fits; k++) {
                    fits = (ok[k][i][j] && ok[length - k][i + k][j + k]) || (ok[k][i][j + length - k] && ok[length - k][i + k][j]);
                }
                ok[length][i][j] = fits;
            }
        }
    }
    bool result = ok[n][0][0];
    free(ok);
    return result;
}
//// sub
Memoize on `(a, b)` in a `HashMap`. => The parts are given by their starts and their length, so nothing is copied, and the results are kept in a table for these three numbers.
//// test
TEST(checks) {
    CHECK(is_scramble("great", "rgeat"));
    CHECK(!is_scramble("abcde", "caebd"));
    CHECK(is_scramble("a", "a"));
    CHECK(is_scramble("abcdbdacbdac", "bdacabcdbdac"));
}
