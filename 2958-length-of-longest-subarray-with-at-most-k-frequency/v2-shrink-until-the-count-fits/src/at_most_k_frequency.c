#include "at_most_k_frequency.h"

#include "hash_map.h"
#include "util.h"

int max_subarray_length(const int *nums, int n, int k) {
    HashMap count = {0};
    int best = 0;
    for (int left = 0, right = 0; right < n; right++) {
        ++*map_at(&count, nums[right]);
        while (map_get(&count, nums[right], 0) > k) --*map_at(&count, nums[left++]);
        best = imax(best, right - left + 1);
    }
    map_free(&count);
    return best;
}
