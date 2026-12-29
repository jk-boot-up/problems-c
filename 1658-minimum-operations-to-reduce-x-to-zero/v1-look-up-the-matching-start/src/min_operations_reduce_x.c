#include "min_operations_reduce_x.h"

#include "hash_map.h"
#include "util.h"

int min_operations(const int *nums, int n, int x) {
    HashMap front = {0}; /* sum of the first numbers -> how many they are */
    int sum = 0, best = n + 1;
    map_put(&front, 0, 0);
    for (int i = 0; i < n; i++) map_put(&front, sum += nums[i], i + 1);
    sum = 0;
    for (int taken = 0; taken <= n; taken++) { /* taken from the end */
        int first = (int)map_get(&front, x - sum, n + 1);
        if (first + taken <= n) best = imin(best, first + taken);
        if (taken < n) sum += nums[n - 1 - taken];
    }
    map_free(&front);
    return best > n ? -1 : best;
}
