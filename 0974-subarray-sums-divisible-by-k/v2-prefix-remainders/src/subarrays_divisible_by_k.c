#include "subarrays_divisible_by_k.h"

#include <stdlib.h>

#include "alloc.h"

int subarrays_div_by_k(const int *nums, int n, int k) {
    int *seen = xcalloc((size_t)k, sizeof *seen), remainder = 0, total = 0;
    seen[0] = 1;
    for (int i = 0; i < n; i++) {
        remainder = (remainder + nums[i]) % k;
        if (remainder < 0) remainder += k;
        total += seen[remainder]++;
    }
    free(seen);
    return total;
}
