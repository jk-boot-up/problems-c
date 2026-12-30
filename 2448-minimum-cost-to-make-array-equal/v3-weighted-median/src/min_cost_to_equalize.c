#include "min_cost_to_equalize.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

long long min_cost(const int *nums, const int *cost, int n) {
    int (*items)[2] = xmalloc((size_t)n * sizeof *items); /* {number, cost} */
    long long weight = 0, left = 0, total = 0;
    for (int i = 0; i < n; i++) {
        items[i][0] = nums[i];
        items[i][1] = cost[i];
        weight += cost[i];
    }
    qsort(items, (size_t)n, sizeof *items, cmp_first);
    int median = 0;
    for (; 2 * (left + items[median][1]) < weight; median++) left += items[median][1];
    for (int i = 0; i < n; i++) total += (long long)abs(items[i][0] - items[median][0]) * items[i][1];
    free(items);
    return total;
}
