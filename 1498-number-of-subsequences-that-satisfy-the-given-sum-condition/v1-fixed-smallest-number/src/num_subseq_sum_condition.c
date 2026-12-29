#include "num_subseq_sum_condition.h"

#include <stdlib.h>

#include "util.h"

#define MOD 1000000007

int num_subseq(const int *nums, int n, int target) {
    int *a = copy_ints(nums, n);
    sort_ints(a, n);
    long long total = 0;
    for (int i = 0; i < n && 2 * a[i] <= target; i++) { /* a[i] is the minimum */
        long long ways = 1;
        for (int j = i + 1; j < n && a[i] + a[j] <= target; j++) ways = 2 * ways % MOD;
        total += ways;
    }
    free(a);
    return (int)(total % MOD);
}
