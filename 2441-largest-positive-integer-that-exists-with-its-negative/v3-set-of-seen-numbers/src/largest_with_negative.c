#include "largest_with_negative.h"

#include <stdlib.h>

#include "hash_map.h"
#include "util.h"

int find_max_k(const int *nums, int n) {
    HashMap seen = {0};
    int best = -1;
    for (int i = 0; i < n; i++) {
        if (map_has(&seen, -nums[i])) best = imax(best, abs(nums[i]));
        map_add(&seen, nums[i]);
    }
    map_free(&seen);
    return best;
}
