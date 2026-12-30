//// h
/*
 * Builds target from left to right: each letter comes from any of the count words (all equally long), from a column to the
 * right of the previous one. Returns the number of ways, modulo 1,000,000,007.
 */
int num_ways(char *const *words, int count, const char *target);
//// v1
typedef struct {
    const char *target;
    int size, columns;
    int (*letters)[26]; /* letters[c][x]: words with letter x in column c */
    long long *memo;    /* for each letter of target and each column; -1 = not known yet */
} State;

/* Ways to form the target from letter j on with the columns from column on. */
static long long ways(State *s, int j, int column) {
    if (j == s->size) return 1;
    if (s->columns - column < s->size - j) return 0;
    long long *known = &s->memo[j * s->columns + column];
    if (*known >= 0) return *known;
    long long use = s->letters[column][s->target[j] - 'a'], sum = ways(s, j, column + 1);
    if (use > 0) sum += use * ways(s, j + 1, column + 1);
    return *known = sum % 1000000007;
}

int num_ways(char *const *words, int count, const char *target) {
    State s = {.target = target, .size = (int)strlen(target), .columns = (int)strlen(words[0])};
    int cells = s.size * s.columns;
    s.letters = xcalloc((size_t)s.columns, sizeof *s.letters);
    s.memo = xmalloc((size_t)cells * sizeof *s.memo);
    for (int i = 0; i < cells; i++) s.memo[i] = -1;
    for (int w = 0; w < count; w++) {
        for (int c = 0; c < s.columns; c++) s.letters[c][words[w][c] - 'a']++;
    }
    int result = (int)ways(&s, 0, 0);
    free(s.letters);
    free(s.memo);
    return result;
}
//// v2
int num_ways(char *const *words, int count, const char *target) {
    int size = (int)strlen(target);
    long long *ways = xcalloc((size_t)size + 1, sizeof *ways); /* ways[j]: for the first j letters */
    ways[0] = 1;
    for (int column = 0; words[0][column]; column++) {
        int letters[26] = {0};
        for (int w = 0; w < count; w++) letters[words[w][column] - 'a']++;
        for (int j = imin(size, column + 1); j > 0; j--) {
            ways[j] = (ways[j] + ways[j - 1] * letters[target[j - 1] - 'a']) % 1000000007;
        }
    }
    int result = (int)ways[size];
    free(ways);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(6, num_ways(STRS("acca", "bbbb", "caca"), "aba"));
    CHECK_INT(4, num_ways(STRS("abba", "baab"), "bab"));
    CHECK_INT(1, num_ways(STRS("abcd"), "abcd"));
    CHECK_INT(0, num_ways(STRS("ab"), "abc"));
}
