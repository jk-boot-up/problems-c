//// h
/* Returns the number of primes below n. */
int count_primes(int n);
//// v1
static bool is_prime(int x) {
    for (int d = 2; (long long)d * d <= x; d++) {
        if (x % d == 0) return false;
    }
    return true;
}

int count_primes(int n) {
    int count = 0;
    for (int x = 2; x < n; x++) count += is_prime(x);
    return count;
}
//// v2
int count_primes(int n) {
    bool *composite = xcalloc((size_t)n + 1, sizeof *composite);
    int count = 0;
    for (int i = 2; i < n; i++) {
        if (composite[i]) continue;
        count++;
        for (long long j = (long long)i * i; j < n; j += i) composite[j] = true;
    }
    free(composite);
    return count;
}
//// test
TEST(counts) {
    int cases[][2] = {{0, 0}, {1, 0}, {2, 0}, {3, 1}, {10, 4}, {11, 4}, {12, 5}, {100, 25}, {10000, 1229}};
    for (int i = 0; i < 9; i++) CHECK_INT(cases[i][1], count_primes(cases[i][0]));
}
