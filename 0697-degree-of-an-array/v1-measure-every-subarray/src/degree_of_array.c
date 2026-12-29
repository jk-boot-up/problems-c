#include "degree_of_array.h"

#include "hash_map.h"
#include "util.h"

int find_shortest_sub_array(const int *nums, int n) {
    HashMap all = {0};
    int degree = 0, best = n;
    for (int i = 0; i < n; i++) degree = imax(degree, (int)++*map_at(&all, nums[i]));
    map_free(&all);
    for (int i = 0; i < n; i++) {
        HashMap count = {0};
        for (int j = i; j < n; j++) {
            if (++*map_at(&count, nums[j]) < degree) continue;
            best = imin(best, j - i + 1);
            break;
        }
        map_free(&count);
    }
    return best;
}
