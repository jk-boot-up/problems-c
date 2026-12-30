#include "nice_subarrays.h"

#include <stdlib.h>

#include "alloc.h"

int number_of_subarrays(const int *nums, int n, int k) {
    int *seen = xcalloc((size_t)n + 1, sizeof *seen), odd = 0, total = 0; /* beginnings per count of odd numbers */
    seen[0] = 1;
    for (int i = 0; i < n; i++) {
        odd += nums[i] % 2;
        if (odd >= k) total += seen[odd - k];
        seen[odd]++;
    }
    free(seen);
    return total;
}
