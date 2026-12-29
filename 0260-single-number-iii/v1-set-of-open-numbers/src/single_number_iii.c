#include "single_number_iii.h"

#include <stdlib.h>

#include "hash_map.h"

void single_number(const int *nums, int n, int out[2]) {
    HashMap open = {0};
    for (int i = 0; i < n; i++) {
        if (!map_add(&open, nums[i])) map_remove(&open, nums[i]);
    }
    int size = 0;
    for (MapEntry *e = map_next(&open, NULL); e; e = map_next(&open, e)) out[size++] = (int)e->key;
    map_free(&open);
}
