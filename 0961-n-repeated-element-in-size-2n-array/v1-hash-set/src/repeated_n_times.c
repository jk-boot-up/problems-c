#include "repeated_n_times.h"

#include "hash_map.h"

int repeated_n_times(const int *nums, int count) {
    HashMap seen = {0};
    int i = 0;
    while (i < count - 1 && map_add(&seen, nums[i])) i++;
    map_free(&seen);
    return nums[i];
}
