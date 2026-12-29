#include "smaller_than_current.h"

#include <stdlib.h>

#include "hash_map.h"
#include "util.h"

void smaller_numbers_than_current(const int *nums, int n, int *out) {
    int *sorted = copy_ints(nums, n);
    sort_ints(sorted, n);
    HashMap first = {0}; /* the first place of each number; going backwards, it is stored last */
    for (int i = n - 1; i >= 0; i--) map_put(&first, sorted[i], i);
    for (int i = 0; i < n; i++) out[i] = (int)map_get(&first, nums[i], 0);
    map_free(&first);
    free(sorted);
}
