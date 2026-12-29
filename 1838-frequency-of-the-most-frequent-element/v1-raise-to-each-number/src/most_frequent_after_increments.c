#include "most_frequent_after_increments.h"

#include <stdlib.h>

#include "util.h"

int max_frequency(const int *nums, int n, int k) {
    int *a = copy_ints(nums, n), best = 0;
    sort_ints(a, n);
    for (int i = 0; i < n; i++) { /* raise the numbers in front to a[i] */
        int left = k, j = i;
        for (; j >= 0 && a[i] - a[j] <= left; j--) left -= a[i] - a[j];
        best = imax(best, i - j);
    }
    free(a);
    return best;
}
