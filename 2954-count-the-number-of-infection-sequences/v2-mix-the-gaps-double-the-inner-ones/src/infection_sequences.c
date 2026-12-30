#include "infection_sequences.h"

#include <stdlib.h>

#include "alloc.h"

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
