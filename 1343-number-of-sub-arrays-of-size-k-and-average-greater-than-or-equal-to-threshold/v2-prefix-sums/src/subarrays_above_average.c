#include "subarrays_above_average.h"

#include <stdlib.h>

#include "alloc.h"

int num_of_subarrays(const int *arr, int n, int k, int threshold) {
    int *prefix = xcalloc((size_t)n + 1, sizeof *prefix), count = 0;
    for (int i = 0; i < n; i++) prefix[i + 1] = prefix[i] + arr[i];
    for (int i = k; i <= n; i++) count += prefix[i] - prefix[i - k] >= k * threshold;
    free(prefix);
    return count;
}
