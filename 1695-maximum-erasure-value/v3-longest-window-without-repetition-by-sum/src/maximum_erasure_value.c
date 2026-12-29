#include "maximum_erasure_value.h"

#include "hash_map.h"
#include "util.h"

int maximum_unique_subarray(const int *nums, int n) {
    HashMap window = {0};
    int sum = 0, best = 0, from = 0;
    for (int i = 0; i < n; i++) {
        while (!map_add(&window, nums[i])) {
            map_remove(&window, nums[from]);
            sum -= nums[from++];
        }
        sum += nums[i];
        best = imax(best, sum);
    }
    map_free(&window);
    return best;
}
