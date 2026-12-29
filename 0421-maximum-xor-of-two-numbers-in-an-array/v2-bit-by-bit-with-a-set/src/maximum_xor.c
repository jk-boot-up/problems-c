#include "maximum_xor.h"

#include "hash_map.h"

int find_maximum_xor(const int *nums, int n) {
    int best = 0;
    for (int b = 30; b >= 0; b--) {
        int candidate = best >> b | 1; /* best has zeros from bit b on */
        HashMap prefixes = {0};
        for (int i = 0; i < n; i++) {
            map_add(&prefixes, nums[i] >> b);
            if (!map_has(&prefixes, nums[i] >> b ^ candidate)) continue;
            best |= 1 << b;
            break;
        }
        map_free(&prefixes);
    }
    return best;
}
