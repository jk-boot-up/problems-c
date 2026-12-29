#include "single_number.h"

#include <stdlib.h>

#include "hash_map.h"

int single_number(const int *nums, int n) {
    HashMap seen = {0}; /* the values seen an odd number of times */
    for (int i = 0; i < n; i++) {
        if (!map_add(&seen, nums[i])) map_remove(&seen, nums[i]);
    }
    int single = (int)map_next(&seen, NULL)->key;
    map_free(&seen);
    return single;
}
