#include "good_subarrays_with_pairs.h"

#include "hash_map.h"

long long count_good(const int *nums, int n, int k) {
    long long good = 0;
    for (int i = 0; i < n; i++) {
        HashMap count = {0};
        long long pairs = 0;
        for (int j = i; j < n; j++) {
            pairs += (*map_at(&count, nums[j]))++;
            if (pairs < k) continue;
            good += n - j;
            break;
        }
        map_free(&count);
    }
    return good;
}
