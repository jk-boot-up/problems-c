#include "remove_duplicates_ii.h"

#include "hash_map.h"

int remove_duplicates(int *nums, int n) {
    HashMap kept = {0}; /* value -> how often it was kept */
    int size = 0;
    for (int i = 0; i < n; i++) {
        long long *count = map_at(&kept, nums[i]);
        if (*count == 2) continue;
        ++*count;
        nums[size++] = nums[i];
    }
    map_free(&kept);
    return size;
}
