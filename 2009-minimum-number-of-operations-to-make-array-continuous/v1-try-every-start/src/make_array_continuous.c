#include "make_array_continuous.h"

#include <stdlib.h>

#include "hash_map.h"
#include "util.h"

int min_operations(const int *nums, int n) {
    HashMap values = {0};
    int keep = 0;
    for (int i = 0; i < n; i++) map_add(&values, nums[i]);
    for (MapEntry *x = NULL; (x = map_next(&values, x));) {
        int inside = 0;
        for (MapEntry *y = NULL; (y = map_next(&values, y));) inside += y->key >= x->key && y->key - x->key < n;
        keep = imax(keep, inside);
    }
    map_free(&values);
    return n - keep;
}
