#include "num_subseq_sum_condition.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

#define MOD 1000000007

int num_subseq(const int *nums, int n, int target) {
    int *a = copy_ints(nums, n), lo = 0, hi = n - 1;
    long long *power = xmalloc((size_t)n * sizeof *power), count = 0; /* power[i] = 2^i */
    sort_ints(a, n);
    power[0] = 1;
    for (int i = 1; i < n; i++) power[i] = power[i - 1] * 2 % MOD;
    while (lo <= hi) {
        if (a[lo] + a[hi] <= target) {
            count = (count + power[hi - lo]) % MOD;
            lo++;
        } else {
            hi--;
        }
    }
    free(a);
    free(power);
    return (int)count;
}
