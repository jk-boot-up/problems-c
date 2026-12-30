#include "partition_k_subsets.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

bool can_partition_k_subsets(const int *nums, int n, int k) {
    int sum = 0, all = (1 << n) - 1;
    for (int i = 0; i < n; i++) sum += nums[i];
    if (sum % k != 0) return false;
    int target = sum / k, *fill = xmalloc(((size_t)all + 1) * sizeof *fill); /* sum in the open group, or -1 */
    for (int mask = 0; mask <= all; mask++) fill[mask] = mask == 0 ? 0 : -1;
    for (int mask = 0; mask < all; mask++) {
        if (fill[mask] < 0) continue;
        for (int i = 0; i < n; i++) {
            if ((mask >> i & 1) || fill[mask] + nums[i] > target) continue;
            fill[mask | 1 << i] = (fill[mask] + nums[i]) % target;
        }
    }
    bool possible = fill[all] == 0;
    free(fill);
    return possible;
}
