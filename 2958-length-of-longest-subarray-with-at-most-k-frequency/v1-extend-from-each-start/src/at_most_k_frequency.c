#include "at_most_k_frequency.h"

#include "hash_map.h"
#include "util.h"

int max_subarray_length(const int *nums, int n, int k) {
    int best = 0;
    for (int i = 0; i < n; i++) {
        HashMap count = {0};
        int j = i;
        while (j < n && ++*map_at(&count, nums[j]) <= k) j++;
        best = imax(best, j - i);
        map_free(&count);
    }
    return best;
}
