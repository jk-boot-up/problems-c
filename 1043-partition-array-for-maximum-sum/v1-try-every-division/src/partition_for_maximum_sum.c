#include "partition_for_maximum_sum.h"

#include "util.h"

int max_sum_after_partitioning(const int *arr, int n, int k) {
    int max = 0, best = 0;
    for (int length = 1; length <= imin(n, k); length++) { /* of the first part */
        max = imax(max, arr[length - 1]);
        best = imax(best, max * length + max_sum_after_partitioning(arr + length, n - length, k));
    }
    return best;
}
