#include "max_frequency_elements.h"

#include <stdlib.h>

#include "hash_map.h"
#include "util.h"

int max_frequency_elements(const int *nums, int n) {
    HashMap count = {0};
    int most = 0, total = 0;
    for (int i = 0; i < n; i++) ++*map_at(&count, nums[i]);
    for (MapEntry *e = NULL; (e = map_next(&count, e));) most = imax(most, (int)e->value);
    for (MapEntry *e = NULL; (e = map_next(&count, e));) {
        if (e->value == most) total += most;
    }
    map_free(&count);
    return total;
}
