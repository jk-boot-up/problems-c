#include "first_missing_positive.h"

#include "hash_map.h"

int first_missing_positive(const int *nums, int n) {
    HashMap present = {0};
    for (int i = 0; i < n; i++) map_add(&present, nums[i]);
    int candidate = 1;
    while (map_has(&present, candidate)) candidate++;
    map_free(&present);
    return candidate;
}
