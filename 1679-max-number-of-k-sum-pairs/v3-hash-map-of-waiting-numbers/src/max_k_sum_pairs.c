#include "max_k_sum_pairs.h"

#include "hash_map.h"

int max_operations(const int *nums, int n, int k) {
    HashMap waiting = {0}; /* number -> how many of it have no partner yet */
    int ops = 0;
    for (int i = 0; i < n; i++) {
        long long *partner = map_find(&waiting, k - nums[i]);
        if (partner && *partner > 0) {
            --*partner;
            ops++;
        } else {
            ++*map_at(&waiting, nums[i]);
        }
    }
    map_free(&waiting);
    return ops;
}
