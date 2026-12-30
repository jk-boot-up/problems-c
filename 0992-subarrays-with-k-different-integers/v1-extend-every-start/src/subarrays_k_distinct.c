#include "subarrays_k_distinct.h"

#include <stdlib.h>

#include "alloc.h"

int subarrays_with_k_distinct(const int *nums, int n, int k) {
    int *seen = xcalloc((size_t)n + 1, sizeof *seen), total = 0; /* the last start, from 1 on, that has seen each number */
    for (int i = 0; i < n; i++) {
        int distinct = 0;
        for (int j = i; j < n; j++) {
            distinct += seen[nums[j]] != i + 1;
            seen[nums[j]] = i + 1;
            if (distinct > k) break;
            total += distinct == k;
        }
    }
    free(seen);
    return total;
}
