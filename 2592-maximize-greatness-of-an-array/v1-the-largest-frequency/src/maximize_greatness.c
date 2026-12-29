#include "maximize_greatness.h"

#include "hash_map.h"
#include "util.h"

int maximize_greatness(const int *nums, int n) {
    HashMap count = {0};
    int most = 0;
    for (int i = 0; i < n; i++) most = imax(most, (int)++*map_at(&count, nums[i]));
    map_free(&count);
    return n - most;
}
