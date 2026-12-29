#include "count_palindromic_subsequences.h"

#include <string.h>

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
