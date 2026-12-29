#include "square_pattern.h"

#include <stdlib.h>

#include "hash_map.h"
#include "util.h"

int maximum_length(const int *nums, int n) {
    HashMap count = {0};
    for (int i = 0; i < n; i++) ++*map_at(&count, nums[i]);
    int ones = (int)map_get(&count, 1, 0), best = ones % 2 == 1 ? ones : ones - 1;
    for (MapEntry *e = NULL; (e = map_next(&count, e));) {
        if (e->key == 1) continue;
        int length = 0;
        long long x = e->key;
        for (; map_get(&count, x, 0) >= 2; x *= x) length += 2;
        best = imax(best, map_has(&count, x) ? length + 1 : length - 1);
    }
    map_free(&count);
    return best;
}
