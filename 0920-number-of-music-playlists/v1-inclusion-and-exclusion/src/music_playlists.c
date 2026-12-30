#include "music_playlists.h"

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

int num_music_playlists(int n, int goal, int k) {
    long long *factorial = xmalloc(((size_t)n + 1) * sizeof *factorial), sum = 0;
    factorial[0] = 1;
    for (int i = 1; i <= n; i++) factorial[i] = factorial[i - 1] * i % MOD;
    for (int m = k + 1; m <= n; m++) { /* playlists from only m songs */
        long long term = power(m - k, goal - k) * power(factorial[n - m] * factorial[m - k] % MOD, MOD - 2) % MOD;
        sum += (n - m) % 2 == 0 ? term : MOD - term;
    }
    int result = (int)(sum % MOD * factorial[n] % MOD);
    free(factorial);
    return result;
}
