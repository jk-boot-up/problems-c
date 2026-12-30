#include "equal_divisible_pairs.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"

static int gcd(int a, int b) { return b == 0 ? a : gcd(b, a % b); }

int count_pairs(const int *nums, int n, int k) {
    HashMap row = {0};                                         /* value -> its row in count */
    int (*count)[k + 1] = xcalloc((size_t)n, sizeof *count), pairs = 0; /* earlier indices i by gcd(i, k) */
    for (int j = 0; j < n; j++) {
        if (!map_has(&row, nums[j])) map_put(&row, nums[j], row.size);
        int *same = count[map_get(&row, nums[j], 0)], g = gcd(j, k);
        for (int d = 1; d <= k; d++) {
            if (d * g % k == 0) pairs += same[d];
        }
        same[g]++;
    }
    map_free(&row);
    free(count);
    return pairs;
}
