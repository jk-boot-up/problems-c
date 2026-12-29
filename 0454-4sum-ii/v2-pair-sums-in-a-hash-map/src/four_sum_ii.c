#include "four_sum_ii.h"

#include "hash_map.h"

int four_sum_count(const int *nums1, const int *nums2, const int *nums3, const int *nums4, int n) {
    HashMap pairs = {0}; /* sum of the first two numbers -> number of ways */
    for (int a = 0; a < n; a++) {
        for (int b = 0; b < n; b++) ++*map_at(&pairs, nums1[a] + nums2[b]);
    }
    long long count = 0;
    for (int c = 0; c < n; c++) {
        for (int d = 0; d < n; d++) count += map_get(&pairs, -(nums3[c] + nums4[d]), 0);
    }
    map_free(&pairs);
    return (int)count;
}
