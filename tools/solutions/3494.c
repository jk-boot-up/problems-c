//// h
/*
 * n wizards work on m potions in the given orders. Wizard i needs skill[i] * mana[j] for potion j and must start as soon as
 * the wizard before has finished it. Returns the earliest time at which all potions are done.
 */
long long min_time(const int *skill, int n, const int *mana, int m);
//// v1
long long min_time(const int *skill, int n, const int *mana, int m) {
    long long *done = xcalloc((size_t)n, sizeof *done); /* when each wizard is free */
    for (int j = 0; j < m; j++) {
        long long t = 0;
        for (int i = 0; i < n; i++) t = lmax(t, done[i]) + (long long)skill[i] * mana[j];
        done[n - 1] = t;
        for (int i = n - 2; i >= 0; i--) done[i] = done[i + 1] - (long long)skill[i + 1] * mana[j];
    }
    long long result = done[n - 1];
    free(done);
    return result;
}
//// v2
long long min_time(const int *skill, int n, const int *mana, int m) {
    long long start = 0, sum = 0;
    for (int i = 0; i < n; i++) sum += skill[i];
    for (int j = 1; j < m; j++) {
        long long before = 0, wait = 0; /* before: sum of the skills of the earlier wizards */
        for (int i = 0; i < n; i++) {
            wait = lmax(wait, (before + skill[i]) * mana[j - 1] - before * mana[j]);
            before += skill[i];
        }
        start += wait;
    }
    return start + sum * mana[m - 1];
}
//// test
TEST(examples) {
    CHECK_INT(110, min_time(INTS(1, 5, 2, 4), INTS(5, 1, 4, 2)));
    CHECK_INT(5, min_time(INTS(1, 1, 1), INTS(1, 1, 1)));
    CHECK_INT(21, min_time(INTS(1, 2, 3, 4), INTS(1, 2)));
    CHECK_INT(25000000, min_time(INTS(5000), INTS(5000)));
}
