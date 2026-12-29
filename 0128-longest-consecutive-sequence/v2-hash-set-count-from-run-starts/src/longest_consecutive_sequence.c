#include "longest_consecutive_sequence.h"

#include <stdlib.h>

#include "hash_map.h"
#include "util.h"

int longest_consecutive(const int *nums, int n) {
    HashMap set = {0};
    for (int i = 0; i < n; i++) map_add(&set, nums[i]);
    int best = 0;
    for (MapEntry *e = map_next(&set, NULL); e; e = map_next(&set, e)) {
        if (!map_has(&set, e->key - 1)) { /* the start of a run */
            int len = 1;
            while (map_has(&set, e->key + len)) len++;
            best = imax(best, len);
        }
    }
    map_free(&set);
    return best;
}
