#include "sum_divisible_by_p.h"

#include "hash_map.h"
#include "util.h"

int min_subarray(const int *nums, int n, int p) {
    long long target = 0, prefix = 0; /* remainders */
    for (int i = 0; i < n; i++) target = (target + nums[i]) % p;
    if (target == 0) return 0;
    HashMap last = {0}; /* remainder of a prefix -> index of its last number */
    int best = n;
    map_put(&last, 0, -1);
    for (int i = 0; i < n; i++) {
        prefix = (prefix + nums[i]) % p;
        const long long *before = map_find(&last, (prefix - target + p) % p);
        if (before) best = imin(best, i - (int)*before);
        map_put(&last, prefix, i);
    }
    map_free(&last);
    return best == n ? -1 : best;
}
