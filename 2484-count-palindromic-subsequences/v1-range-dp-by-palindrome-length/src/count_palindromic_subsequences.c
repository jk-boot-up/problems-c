#include "count_palindromic_subsequences.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"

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
