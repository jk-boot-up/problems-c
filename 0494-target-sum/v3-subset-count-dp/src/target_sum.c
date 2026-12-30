#include "target_sum.h"

#include <stdlib.h>

#include "alloc.h"

int find_target_sum_ways(const int *nums, int n, int target) {
    int total = 0;
    for (int i = 0; i < n; i++) total += nums[i];
    if (abs(target) > total || (total + target) % 2 != 0) return 0;
    int goal = (total + target) / 2; /* the sum of the values that get a + */
    int *ways = xcalloc((size_t)goal + 1, sizeof *ways);
    ways[0] = 1;
    for (int i = 0; i < n; i++) {
        for (int s = goal; s >= nums[i]; s--) ways[s] += ways[s - nums[i]];
    }
    int result = ways[goal];
    free(ways);
    return result;
}
