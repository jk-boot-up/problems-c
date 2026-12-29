#include "degree_of_array.h"

#include "hash_map.h"

int find_shortest_sub_array(const int *nums, int n) {
    HashMap first = {0}, count = {0}; /* first index and number of copies */
    int degree = 0, best = 0;
    for (int i = 0; i < n; i++) {
        if (!map_has(&first, nums[i])) map_put(&first, nums[i], i);
        int copies = (int)++*map_at(&count, nums[i]), length = i - (int)map_get(&first, nums[i], 0) + 1;
        if (copies < degree || (copies == degree && length >= best)) continue;
        degree = copies;
        best = length;
    }
    map_free(&first);
    map_free(&count);
    return best;
}
