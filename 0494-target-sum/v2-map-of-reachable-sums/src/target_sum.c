#include "target_sum.h"

#include <stdlib.h>

#include "hash_map.h"

int find_target_sum_ways(const int *nums, int n, int target) {
    HashMap ways = {0}; /* sum -> number of ways to reach it */
    map_put(&ways, 0, 1);
    for (int i = 0; i < n; i++) {
        HashMap next = {0};
        for (MapEntry *e = map_next(&ways, NULL); e; e = map_next(&ways, e)) {
            *map_at(&next, e->key + nums[i]) += e->value;
            *map_at(&next, e->key - nums[i]) += e->value;
        }
        map_free(&ways);
        ways = next;
    }
    int result = (int)map_get(&ways, target, 0);
    map_free(&ways);
    return result;
}
