#include "put_marbles_in_bags.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

/* Returns the largest cost with every weight multiplied by sign. */
static long long best(const int *weights, int n, int k, int sign) {
    const long long none = LLONG_MIN / 2;
    size_t size = ((size_t)n + 1) * sizeof(long long);
    long long *prev = xmalloc(size), *next = xmalloc(size); /* prev[j]: the first j marbles in b - 1 bags */
    for (int j = 0; j <= n; j++) prev[j] = j == 0 ? 0 : none;
    for (int b = 1; b <= k; b++) {
        for (int j = 0; j <= n; j++) {
            next[j] = none;
            for (int i = b - 1; i < j; i++) {
                next[j] = lmax(next[j], prev[i] + (long long)sign * ((long long)weights[i] + weights[j - 1]));
            }
        }
        long long *t = prev;
        prev = next;
        next = t;
    }
    long long result = prev[n];
    free(prev);
    free(next);
    return result;
}

long long put_marbles(const int *weights, int n, int k) {
    return best(weights, n, k, 1) + best(weights, n, k, -1);
}
