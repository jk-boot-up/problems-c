#include "sum_after_negations.h"

#include <limits.h>
#include <stdlib.h>

#include "util.h"

int largest_sum_after_k_negations(const int *nums, int n, int k) {
    int *sorted = copy_ints(nums, n), sum = 0, smallest = INT_MAX;
    sort_ints(sorted, n);
    for (int i = 0; i < n && k > 0 && sorted[i] < 0; i++, k--) sorted[i] = -sorted[i];
    for (int i = 0; i < n; i++) {
        sum += sorted[i];
        smallest = imin(smallest, abs(sorted[i]));
    }
    free(sorted);
    return k % 2 == 0 ? sum : sum - 2 * smallest;
}
