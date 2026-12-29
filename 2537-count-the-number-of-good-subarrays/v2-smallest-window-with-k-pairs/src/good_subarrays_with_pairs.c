#include "good_subarrays_with_pairs.h"

#include "hash_map.h"

long long count_good(const int *nums, int n, int k) {
    HashMap count = {0};
    long long pairs = 0, good = 0;
    int from = 0;
    for (int i = 0; i < n; i++) {
        pairs += (*map_at(&count, nums[i]))++;
        while (pairs >= k) pairs -= --*map_at(&count, nums[from++]);
        good += from;
    }
    map_free(&count);
    return good;
}
