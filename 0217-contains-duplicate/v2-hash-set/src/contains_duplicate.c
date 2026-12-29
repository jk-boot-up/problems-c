#include "contains_duplicate.h"

#include <stdbool.h>

#include "hash_map.h"

bool contains_duplicate(const int *nums, int n) {
    HashMap seen = {0};
    bool found = false;
    for (int i = 0; i < n && !found; i++) found = !map_add(&seen, nums[i]);
    map_free(&seen);
    return found;
}
