#include "maximum_erasure_value.h"

#include "hash_map.h"
#include "util.h"

int maximum_unique_subarray(const int *nums, int n) {
    int best = 0;
    for (int from = 0; from < n; from++) {
        HashMap seen = {0};
        int sum = 0;
        for (int i = from; i < n && map_add(&seen, nums[i]); i++) sum += nums[i];
        best = imax(best, sum);
        map_free(&seen);
    }
    return best;
}
