//// h
/*
 * A bomb {x, y, r} also sets off all bombs whose centre is at most r away. Returns the largest number of bombs that go off
 * after setting off a single one.
 */
int maximum_detonation(int (*bombs)[3], int n);
//// v1
int maximum_detonation(int (*bombs)[3], int n) {
    bool (*reach)[n] = xmalloc((size_t)n * sizeof *reach); /* reach[i][j]: bomb i also sets off bomb j */
    int best = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            long long dx = bombs[i][0] - bombs[j][0], dy = bombs[i][1] - bombs[j][1], r = bombs[i][2];
            reach[i][j] = dx * dx + dy * dy <= r * r;
        }
    }
    for (int m = 0; m < n; m++) {
        for (int i = 0; i < n; i++) {
            if (!reach[i][m]) continue;
            for (int j = 0; j < n; j++) reach[i][j] |= reach[m][j];
        }
    }
    for (int i = 0; i < n; i++) {
        int count = 0;
        for (int j = 0; j < n; j++) count += reach[i][j];
        best = imax(best, count);
    }
    free(reach);
    return best;
}
//// v2
static bool reaches(const int *a, const int *b) {
    long long dx = a[0] - b[0], dy = a[1] - b[1], r = a[2];
    return dx * dx + dy * dy <= r * r;
}

/* Sets off bomb i and returns how many more bombs are gone, itself included. */
static int detonate(int (*bombs)[3], int n, int i, bool *gone) {
    int count = 1;
    gone[i] = true;
    for (int j = 0; j < n; j++) {
        if (!gone[j] && reaches(bombs[i], bombs[j])) count += detonate(bombs, n, j, gone);
    }
    return count;
}

int maximum_detonation(int (*bombs)[3], int n) {
    bool *gone = xmalloc((size_t)n * sizeof *gone);
    int best = 0;
    for (int i = 0; i < n; i++) {
        memset(gone, 0, (size_t)n * sizeof *gone);
        best = imax(best, detonate(bombs, n, i, gone));
    }
    free(gone);
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(2, maximum_detonation(ROWS(3, {2, 1, 3}, {6, 1, 4})));
    CHECK_INT(1, maximum_detonation(ROWS(3, {1, 1, 5}, {10, 10, 5})));
    CHECK_INT(5, maximum_detonation(ROWS(3, {1, 2, 3}, {2, 3, 1}, {3, 4, 2}, {4, 5, 3}, {5, 6, 4})));
    CHECK_INT(1, maximum_detonation(ROWS(3, {1, 1, 100000}, {100000, 100000, 1})));
}
