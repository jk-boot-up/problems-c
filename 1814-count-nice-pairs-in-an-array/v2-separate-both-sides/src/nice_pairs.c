#include "nice_pairs.h"

#include "hash_map.h"

static long long reverse(int x) {
    long long reversed = 0;
    for (; x > 0; x /= 10) reversed = 10 * reversed + x % 10;
    return reversed;
}

int count_nice_pairs(const int *nums, int n) {
    HashMap seen = {0}; /* x - rev(x) -> how often */
    long long pairs = 0;
    for (int i = 0; i < n; i++) pairs += (*map_at(&seen, nums[i] - reverse(nums[i])))++;
    map_free(&seen);
    return (int)(pairs % 1000000007);
}
