#include "equal_gcd_subsequences.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

#define MOD 1000000007

static int gcd(int a, int b) { return b == 0 ? a : gcd(b, a % b); }

int subsequence_pair_count(const int *nums, int n) {
    int max = 0;
    for (int i = 0; i < n; i++) max = imax(max, nums[i]);
    size_t size = (size_t)max + 1;
    int (*ways)[max + 1] = xcalloc(size, sizeof *ways), (*next)[max + 1] = xmalloc(size * sizeof *next);
    int *g = xmalloc(size * sizeof *g); /* gcd of each number and the current one */
    ways[0][0] = 1;
    for (int i = 0; i < n; i++) {
        for (int a = 0; a <= max; a++) g[a] = gcd(a, nums[i]);
        memcpy(next, ways, size * sizeof *next);
        for (int a = 0; a <= max; a++) {
            for (int b = 0; b <= max; b++) {
                int w = ways[a][b];
                if (w == 0) continue;
                next[g[a]][b] = (next[g[a]][b] + w) % MOD;
                next[a][g[b]] = (next[a][g[b]] + w) % MOD;
            }
        }
        memcpy(ways, next, size * sizeof *ways);
    }
    long long total = 0;
    for (int d = 1; d <= max; d++) total += ways[d][d];
    free(ways);
    free(next);
    free(g);
    return (int)(total % MOD);
}
