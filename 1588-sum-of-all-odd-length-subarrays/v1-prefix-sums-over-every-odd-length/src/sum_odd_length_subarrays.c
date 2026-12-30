#include "sum_odd_length_subarrays.h"

#include <stdlib.h>

#include "alloc.h"

int sum_odd_length_subarrays(const int *arr, int n) {
    int *prefix = xmalloc((size_t)(n + 1) * sizeof *prefix), sum = 0;
    prefix[0] = 0;
    for (int i = 0; i < n; i++) prefix[i + 1] = prefix[i] + arr[i];
    for (int i = 0; i < n; i++) {
        for (int length = 1; i + length <= n; length += 2) sum += prefix[i + length] - prefix[i];
    }
    free(prefix);
    return sum;
}
