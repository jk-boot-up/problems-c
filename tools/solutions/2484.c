//// h
/* Returns how many subsequences of the digits s are palindromes of length 5, modulo 1,000,000,007. */
int count_palindromes(const char *s);
//// v1
#define MOD 1000000007LL

int count_palindromes(const char *s) {
    int n = (int)strlen(s);
    size_t size = ((size_t)n + 2) * sizeof(long long[n + 2]);
    long long (*inner)[n + 2] = xmalloc(size), (*next)[n + 2] = xmalloc(size); /* palindromes in s[i] to s[j], from 1 on */
    memset(inner, 0, size);
    for (int i = 1; i <= n; i++) {
        for (int j = i; j <= n; j++) inner[i][j] = j - i + 1; /* length 1 */
    }
    for (int length = 3; length <= 5; length += 2) {
        memset(next, 0, size);
        for (int i = n; i >= 1; i--) {
            for (int j = i + 1; j <= n; j++) {
                long long ways = next[i + 1][j] + next[i][j - 1] - next[i + 1][j - 1];
                if (s[i - 1] == s[j - 1]) ways += inner[i + 1][j - 1];
                next[i][j] = (ways % MOD + MOD) % MOD;
            }
        }
        long long (*t)[n + 2] = inner;
        inner = next;
        next = t;
    }
    int result = (int)inner[1][n];
    free(inner);
    free(next);
    return result;
}
//// v2
#define MOD 1000000007LL

int count_palindromes(const char *s) {
    /* before[a][b] and after[a][b] count the pairs "ab" in front of and behind the middle; left and right the digits */
    long long before[10][10] = {{0}}, after[10][10] = {{0}}, left[10] = {0}, right[10] = {0}, total = 0;
    for (int i = (int)strlen(s) - 1; i >= 0; i--) {
        int d = s[i] - '0';
        for (int e = 0; e < 10; e++) after[d][e] += right[e];
        right[d]++;
    }
    for (; *s; s++) {
        int d = *s - '0';
        right[d]--;
        for (int e = 0; e < 10; e++) after[d][e] -= right[e];
        for (int a = 0; a < 10; a++) {
            for (int b = 0; b < 10; b++) total = (total + before[a][b] * after[b][a]) % MOD;
        }
        for (int e = 0; e < 10; e++) before[e][d] += left[e];
        left[d]++;
    }
    return (int)total;
}
//// test
TEST(examples) {
    CHECK_INT(2, count_palindromes("103301"));
    CHECK_INT(21, count_palindromes("0000000"));
    CHECK_INT(2, count_palindromes("9999900000"));
    CHECK_INT(0, count_palindromes("1234"));
    CHECK_INT(1, count_palindromes("12321"));
}
