#include "longest_harmonious_subsequence.h"

#include <stdlib.h>

#include "hash_map.h"
#include "util.h"

int find_lhs(const int *nums, int n) {
    HashMap count = {0};
    for (int i = 0; i < n; i++) ++*map_at(&count, nums[i]);
    long long best = 0;
    for (MapEntry *e = map_next(&count, NULL); e; e = map_next(&count, e)) {
        long long *up = map_find(&count, e->key + 1);
        if (up) best = lmax(best, e->value + *up);
    }
    map_free(&count);
    return (int)best;
}
