#include "partition_k_subsets.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

static bool place(const int *nums, int i, int *bucket, int k, int target) {
    if (i < 0) return true;
    for (int b = 0; b < k; b++) {
        if (bucket[b] + nums[i] > target || (b > 0 && bucket[b] == bucket[b - 1])) continue;
        bucket[b] += nums[i];
        if (place(nums, i - 1, bucket, k, target)) return true;
        bucket[b] -= nums[i];
    }
    return false;
}

bool can_partition_k_subsets(const int *nums, int n, int k) {
    int sum = 0;
    for (int i = 0; i < n; i++) sum += nums[i];
    if (sum % k != 0) return false;
    int *sorted = copy_ints(nums, n), *bucket = xcalloc((size_t)k, sizeof *bucket);
    sort_ints(sorted, n);
    bool possible = place(sorted, n - 1, bucket, k, sum / k);
    free(sorted);
    free(bucket);
    return possible;
}
