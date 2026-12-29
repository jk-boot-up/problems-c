#include "find_duplicate.h"

#include "hash_map.h"

int find_duplicate(const int *nums, int n) {
    HashMap seen = {0};
    int duplicate = -1;
    for (int i = 0; i < n && duplicate < 0; i++) {
        if (!map_add(&seen, nums[i])) duplicate = nums[i];
    }
    map_free(&seen);
    return duplicate;
}
