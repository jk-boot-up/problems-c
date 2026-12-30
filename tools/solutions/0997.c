//// h
/* Each pair {a, b} means that a trusts b. Returns the person from 1 to n who trusts nobody and whom all trust, or -1. */
int find_judge(int n, int (*trust)[2], int count);
//// v1
int find_judge(int n, int (*trust)[2], int count) {
    bool (*trusts)[n + 1] = xcalloc((size_t)n + 1, sizeof *trusts);
    for (int i = 0; i < count; i++) trusts[trust[i][0]][trust[i][1]] = true;
    int result = -1;
    for (int judge = 1; judge <= n && result < 0; judge++) {
        bool fits = true;
        for (int other = 1; other <= n; other++) {
            if (other != judge && (trusts[judge][other] || !trusts[other][judge])) fits = false;
        }
        if (fits) result = judge;
    }
    free(trusts);
    return result;
}
//// v2
int find_judge(int n, int (*trust)[2], int count) {
    int *score = xcalloc((size_t)n + 1, sizeof *score), result = -1;
    for (int i = 0; i < count; i++) {
        score[trust[i][0]]--;
        score[trust[i][1]]++;
    }
    for (int p = 1; p <= n; p++) {
        if (score[p] == n - 1) result = p;
    }
    free(score);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(2, find_judge(2, ROWS(2, {1, 2})));
    CHECK_INT(3, find_judge(3, ROWS(2, {1, 3}, {2, 3})));
    CHECK_INT(-1, find_judge(3, ROWS(2, {1, 3}, {2, 3}, {3, 1})));
    CHECK_INT(1, find_judge(1, NULL, 0));
}
