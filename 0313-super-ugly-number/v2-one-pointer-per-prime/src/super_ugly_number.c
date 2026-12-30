#include "super_ugly_number.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int nth_super_ugly_number(int n, const int *primes, int count) {
    long long *ugly = xmalloc((size_t)n * sizeof *ugly);
    int *at = xcalloc((size_t)count, sizeof *at); /* at[j] = place whose multiple with prime j comes next */
    ugly[0] = 1;
    for (int i = 1; i < n; i++) {
        long long next = LLONG_MAX;
        for (int j = 0; j < count; j++) next = lmin(next, ugly[at[j]] * primes[j]);
        ugly[i] = next;
        for (int j = 0; j < count; j++) {
            if (ugly[at[j]] * primes[j] == next) at[j]++;
        }
    }
    int result = (int)ugly[n - 1];
    free(ugly);
    free(at);
    return result;
}
