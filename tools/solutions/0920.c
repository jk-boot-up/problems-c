//// h
/*
 * A playlist has goal songs, contains each of n songs at least once, and repeats a song only after k others. Returns the
 * number of such playlists, modulo 1,000,000,007.
 */
int num_music_playlists(int n, int goal, int k);
//// v1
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
//// v2
int num_music_playlists(int n, int goal, int k) {
    long long *ways = xcalloc((size_t)n + 1, sizeof *ways); /* ways[j]: playlists with j different songs */
    ways[0] = 1;
    for (int length = 1; length <= goal; length++) {
        for (int j = n; j > 0; j--) ways[j] = (ways[j - 1] * (n - j + 1) + ways[j] * imax(0, j - k)) % 1000000007;
        ways[0] = 0;
    }
    int result = (int)ways[n];
    free(ways);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(6, num_music_playlists(3, 3, 1));
    CHECK_INT(6, num_music_playlists(2, 3, 0));
    CHECK_INT(2, num_music_playlists(2, 3, 1));
    CHECK_INT(36, num_music_playlists(3, 4, 0));
}
