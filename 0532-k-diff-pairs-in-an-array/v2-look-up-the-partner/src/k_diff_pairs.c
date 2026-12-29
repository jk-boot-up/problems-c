#include "k_diff_pairs.h"

#include <stdlib.h>

#include "hash_map.h"

int find_pairs(const int *nums, int n, int k) {
    HashMap count = {0};
    int pairs = 0;
    for (int i = 0; i < n; i++) ++*map_at(&count, nums[i]);
    for (MapEntry *e = NULL; (e = map_next(&count, e));) pairs += k == 0 ? e->value > 1 : map_has(&count, e->key + k);
    map_free(&count);
    return pairs;
}
