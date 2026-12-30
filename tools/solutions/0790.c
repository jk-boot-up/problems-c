//// h
/* Returns in how many ways dominoes and L-shaped trominoes cover a 2 x n board, modulo 1,000,000,007. */
int num_tilings(int n);
//// v1
#define MOD 1000000007

int num_tilings(int n) {
    /* full[i]: ways to cover i columns; part[i]: the same, but one cell of the next column is covered, too */
    long long *full = xcalloc((size_t)n + 1, sizeof *full), *part = xcalloc((size_t)n + 1, sizeof *part);
    full[0] = full[1] = part[1] = 1;
    for (int i = 2; i <= n; i++) {
        full[i] = (full[i - 1] + full[i - 2] + 2 * part[i - 2]) % MOD;
        part[i] = (full[i - 1] + part[i - 1]) % MOD;
    }
    int result = (int)full[n];
    free(full);
    free(part);
    return result;
}
//// v2
#define MOD 1000000007

int num_tilings(int n) {
    long long *f = xcalloc((size_t)n + 3, sizeof *f);
    f[0] = f[1] = 1;
    f[2] = 2;
    for (int i = 3; i <= n; i++) f[i] = (2 * f[i - 1] + f[i - 3]) % MOD;
    int result = (int)f[n];
    free(f);
    return result;
}
//// test
TEST(counts) {
    CHECK_INT(1, num_tilings(1));
    CHECK_INT(2, num_tilings(2));
    CHECK_INT(5, num_tilings(3));
    CHECK_INT(11, num_tilings(4));
    CHECK_INT(24, num_tilings(5));
    CHECK_INT(312342182, num_tilings(30));
}
