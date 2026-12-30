#include "kth_smallest_pair_distance.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int smallest_distance_pair(const int *nums, int n, int k) {
    int max = 0, distance = 0;
    for (int i = 0; i < n; i++) max = imax(max, nums[i]);
    int *count = xcalloc((size_t)max + 1, sizeof *count); /* number of pairs with each distance */
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) count[abs(nums[i] - nums[j])]++;
    }
    while (k > count[distance]) k -= count[distance++];
    free(count);
    return distance;
}
