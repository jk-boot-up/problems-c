//// h
/*
 * n people stand in a row; the m whose sorted positions are in sick are infected (m >= 1). Again and again a neighbour of an
 * infected person gets infected. Returns the number of possible orders, modulo 1,000,000,007.
 */
int number_of_sequence(int n, const int *sick, int m);
//// v1
#define MOD 1000000007

int number_of_sequence(int n, const int *sick, int m) {
    long long *choose = xcalloc((size_t)n + 1, sizeof *choose), ways = 1; /* one row of Pascal's triangle */
    int row = 0;
    choose[0] = 1;
    for (int i = 0; i <= m; i++) {
        int from = i == 0 ? 0 : sick[i - 1] + 1, to = i == m ? n : sick[i], gap = to - from;
        for (int target = row + gap; row < target; row++) {
            for (int j = row + 1; j > 0; j--) choose[j] = (choose[j] + choose[j - 1]) % MOD;
        }
        ways = ways * choose[gap] % MOD; /* mix this gap into the order so far */
        if (i == 0 || i == m) continue;
        for (int k = 1; k < gap; k++) ways = ways * 2 % MOD; /* from the left or from the right */
    }
    free(choose);
    return (int)ways;
}
//// v2
#define MOD 1000000007LL

static long long power(long long base, long long exponent) {
    long long result = 1;
    for (; exponent > 0; exponent >>= 1, base = base * base % MOD) {
        if (exponent & 1) result = result * base % MOD;
    }
    return result;
}

int number_of_sequence(int n, const int *sick, int m) {
    size_t size = ((size_t)n + 1) * sizeof(long long);
    long long *factorial = xmalloc(size), *inverse = xmalloc(size); /* inverse[i] = 1 / i! */
    factorial[0] = 1;
    for (int i = 1; i <= n; i++) factorial[i] = factorial[i - 1] * i % MOD;
    inverse[n] = power(factorial[n], MOD - 2);
    for (int i = n; i > 0; i--) inverse[i - 1] = inverse[i] * i % MOD;
    long long ways = factorial[n - m] * inverse[sick[0]] % MOD * inverse[n - 1 - sick[m - 1]] % MOD;
    for (int i = 1; i < m; i++) {
        int gap = sick[i] - sick[i - 1] - 1;
        if (gap > 0) ways = ways * inverse[gap] % MOD * power(2, gap - 1) % MOD;
    }
    free(factorial);
    free(inverse);
    return (int)ways;
}
//// test
TEST(examples) {
    CHECK_INT(4, number_of_sequence(5, INTS(0, 4)));
    CHECK_INT(3, number_of_sequence(4, INTS(1)));
    CHECK_INT(1, number_of_sequence(3, INTS(0)));
    CHECK_INT(60, number_of_sequence(7, INTS(1, 4)));
}
