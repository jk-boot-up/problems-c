//// h
/* The count strings consist of zeros and ones. Returns how many of them can be chosen with at most m zeros and n ones. */
int find_max_form(char *const *strs, int count, int m, int n);
//// v1
typedef struct {
    int (*weight)[2]; /* zeros and ones of each string */
    int *memo;        /* result + 1, or 0 if it is not known yet */
    int count, m, n;
} State;

static int best(State *s, int i, int zeros, int ones) {
    if (i == s->count) return 0;
    int *memo = &s->memo[(i * (s->m + 1) + zeros) * (s->n + 1) + ones];
    if (*memo > 0) return *memo - 1;
    int result = best(s, i + 1, zeros, ones);
    int left0 = zeros - s->weight[i][0], left1 = ones - s->weight[i][1];
    if (left0 >= 0 && left1 >= 0) result = imax(result, 1 + best(s, i + 1, left0, left1));
    *memo = result + 1;
    return result;
}

int find_max_form(char *const *strs, int count, int m, int n) {
    State s = {.count = count, .m = m, .n = n};
    s.weight = xcalloc((size_t)count, sizeof *s.weight);
    s.memo = xcalloc((size_t)(count * (m + 1) * (n + 1)), sizeof *s.memo);
    for (int i = 0; i < count; i++) {
        for (const char *c = strs[i]; *c; c++) s.weight[i][*c - '0']++;
    }
    int result = best(&s, 0, m, n);
    free(s.weight);
    free(s.memo);
    return result;
}
//// v2
int find_max_form(char *const *strs, int count, int m, int n) {
    int (*best)[n + 1] = xcalloc((size_t)m + 1, sizeof *best); /* best[i][j]: with at most i zeros and j ones */
    for (int s = 0; s < count; s++) {
        int zeros = 0, ones = 0;
        for (const char *c = strs[s]; *c; c++) *(*c == '0' ? &zeros : &ones) += 1;
        for (int i = m; i >= zeros; i--) {
            for (int j = n; j >= ones; j--) best[i][j] = imax(best[i][j], best[i - zeros][j - ones] + 1);
        }
    }
    int result = best[m][n];
    free(best);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(4, find_max_form(STRS("10", "0001", "111001", "1", "0"), 5, 3));
    CHECK_INT(2, find_max_form(STRS("10", "0", "1"), 1, 1));
    CHECK_INT(0, find_max_form(STRS("000"), 1, 1));
}
